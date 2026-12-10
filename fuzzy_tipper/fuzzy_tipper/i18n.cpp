// Copyright (c) 2026 Pedro Luis Castedo Cepeda
//
// This software is released under the MIT License.
// https://opensource.org/licenses/MIT

module;

#include <unicode/currunit.h>
#include <unicode/datefmt.h>
#include <unicode/locid.h>
#include <unicode/msgfmt.h>
#include <unicode/numberformatter.h>
#include <unicode/numberrangeformatter.h>
#include <unicode/putil.h>
#include <unicode/resbund.h>
#include <unicode/ucurr.h>
#include <unicode/unistr.h>

module fuzzy_tipper.i18n;

namespace fuzzy_tipper {

namespace {

std::string configure_resource_bundle_package(const char* package_path) {
    const std::filesystem::path package{package_path};
    if (package.extension() != ".dat") {
        throw std::invalid_argument("ICU resource package must be a .dat file: " +
                                    package.string());
    }

    const auto directory = std::filesystem::absolute(package.parent_path()).lexically_normal();
    static std::once_flag data_directory_once;
    static std::filesystem::path configured_directory;
    std::call_once(data_directory_once, [&] {
        configured_directory = directory;
        const auto data_directory = configured_directory.string();
        u_setDataDirectory(data_directory.c_str());
    });
    if (directory != configured_directory) {
        throw std::runtime_error("ICU data directory is already configured as '" +
                                 configured_directory.string() + "'");
    }
    return package.stem().string();
}

std::string to_utf8(const icu::UnicodeString& value) {
    std::string result;
    value.toUTF8String(result);
    return result;
}

icu::Formattable to_formattable(const Arg::Value& value) {
    return std::visit(
        [](const auto& argument) -> icu::Formattable {
            using ValueType = std::decay_t<decltype(argument)>;
            if constexpr (std::same_as<ValueType, std::string>) {
                return icu::UnicodeString::fromUTF8(argument);
            } else if constexpr (std::same_as<ValueType, std::int64_t>) {
                return icu::Formattable(argument);
            } else if constexpr (std::same_as<ValueType, double>) {
                return icu::Formattable(argument);
            } else {
                const auto milliseconds =
                    std::chrono::duration_cast<std::chrono::milliseconds>(
                        argument.time_since_epoch())
                        .count();
                return icu::Formattable(static_cast<UDate>(milliseconds),
                                        icu::Formattable::kIsDate);
            }
        },
        value);
}

std::string format_chrono(const icu::DateFormat* formatter,
                          std::chrono::system_clock::time_point value) {
    const auto milliseconds =
        std::chrono::duration_cast<std::chrono::milliseconds>(value.time_since_epoch()).count();
    icu::UnicodeString result;
    formatter->format(static_cast<UDate>(milliseconds), result);
    return to_utf8(result);
}

}  // namespace

struct I18n::Impl {
    icu::Locale locale;
    icu::number::LocalizedNumberFormatter num_fmt;
    icu::number::LocalizedNumberRangeFormatter range_fmt;
    icu::number::LocalizedNumberFormatter curr_fmt;
    icu::CurrencyUnit local_currency;
    std::unique_ptr<icu::DateFormat> date_fmt;
    std::unique_ptr<icu::DateFormat> time_fmt;
    std::unique_ptr<icu::DateFormat> datetime_fmt;
    std::unique_ptr<icu::ResourceBundle> bundle;

    Impl(std::string_view locale_tag, const char* resource_bundle_path) {
        const std::string resource_bundle_package =
            resource_bundle_path ? configure_resource_bundle_package(resource_bundle_path)
                                 : std::string{};

        UErrorCode status = U_ZERO_ERROR;
        if (locale_tag.empty()) {
            locale = icu::Locale::getDefault();
        } else {
            const std::string locale_name{locale_tag};
            const auto posix_locale = locale_name.find_first_of("_.@") != std::string::npos;
            const auto locale_base = locale_name.substr(0, locale_name.find_first_of(".@"));
            if (locale_name == "C" || locale_name == "POSIX" || locale_base == "C" ||
                locale_base == "POSIX") {
                locale = icu::Locale::getRoot();
            } else if (posix_locale) {
                locale = icu::Locale::createCanonical(locale_name.c_str());
                if (locale.isBogus()) {
                    throw std::invalid_argument("Invalid POSIX locale name: " + locale_name);
                }
            } else {
                locale = icu::Locale::forLanguageTag(locale_name, status);
                if (U_FAILURE(status) || locale.isBogus()) {
                    throw std::invalid_argument("Invalid ICU locale tag: " + locale_name +
                                                " (" + u_errorName(status) + ")");
                }
            }
        }

        status = U_ZERO_ERROR;
        local_currency = icu::CurrencyUnit(u"EUR", status);
        if (U_FAILURE(status)) {
            throw std::runtime_error("Failed to initialize the default currency: " +
                                     std::string(u_errorName(status)));
        }

        num_fmt = icu::number::NumberFormatter::withLocale(locale);
        range_fmt = icu::number::NumberRangeFormatter::withLocale(locale);
        curr_fmt = icu::number::NumberFormatter::withLocale(locale);
        date_fmt.reset(icu::DateFormat::createDateInstance(icu::DateFormat::MEDIUM, locale));
        time_fmt.reset(icu::DateFormat::createTimeInstance(icu::DateFormat::SHORT, locale));
        datetime_fmt.reset(icu::DateFormat::createDateTimeInstance(
            icu::DateFormat::MEDIUM, icu::DateFormat::SHORT, locale));

        if (!resource_bundle_path) {
            return;
        }

        status = U_ZERO_ERROR;
        bundle = std::make_unique<icu::ResourceBundle>(resource_bundle_package.c_str(), locale,
                                                       status);
        const UErrorCode load_status = status;
        status = U_ZERO_ERROR;
        icu::Locale actual_locale;
        if (U_SUCCESS(load_status) && load_status != U_USING_DEFAULT_WARNING) {
            actual_locale = bundle->getLocale(ULOC_ACTUAL_LOCALE, status);
        }
        if (U_FAILURE(load_status) || U_FAILURE(status)) {
            std::string error = "Failed to load ICU resource bundle '" +
                                std::string(resource_bundle_path) + "' for locale '" +
                                locale.getName() + "'";
            error += ": ";
            error += u_errorName(U_FAILURE(load_status) ? load_status : status);
            throw std::runtime_error(error);
        }

        if (load_status == U_USING_DEFAULT_WARNING || actual_locale.isBogus() ||
            std::string_view(actual_locale.getLanguage()) != locale.getLanguage()) {
            bundle.reset();
        }

        if (bundle) {
            std::array<UChar, 4> currency_code{};
            status = U_ZERO_ERROR;
            const auto currency_code_length =
                ucurr_forLocale(locale.getName(), currency_code.data(),
                                static_cast<int32_t>(currency_code.size()), &status);
            if (U_FAILURE(status)) {
                throw std::runtime_error(
                    std::string{"Failed to determine local currency for locale '"} +
                    locale.getName() + "': " + u_errorName(status));
            }
            if (currency_code_length == 3) {
                local_currency = icu::CurrencyUnit(currency_code.data(), status);
                if (U_FAILURE(status)) {
                    throw std::runtime_error(
                        std::string{"Failed to determine local currency for locale '"} +
                        locale.getName() + "': " + u_errorName(status));
                }
            }
        }
    }
};

auto I18n::create(std::string_view locale_tag, const char* resource_bundle_path)
    -> std::expected<I18n, std::string> {
    try {
        return I18n{locale_tag, resource_bundle_path};
    } catch (const std::exception& error) {
        return std::unexpected(error.what());
    }
}

I18n::I18n(std::string_view locale_tag, const char* resource_bundle_path)
    : impl_(std::make_unique<Impl>(locale_tag, resource_bundle_path)) {}

I18n::~I18n() = default;
I18n::I18n(I18n&&) noexcept = default;
auto I18n::operator=(I18n&&) noexcept -> I18n& = default;

[[nodiscard]] std::string I18n::number(double val, int max_fraction_digits) const {
    UErrorCode status = U_ZERO_ERROR;
    auto formatted =
        impl_->num_fmt.precision(icu::number::Precision::maxFraction(max_fraction_digits))
            .formatDouble(val, status);
    return to_utf8(formatted.toString(status));
}

[[nodiscard]] std::string I18n::numberRange(double first, double second) const {
    UErrorCode status = U_ZERO_ERROR;
    const auto formatted = impl_->range_fmt.formatFormattableRange(
        icu::Formattable(first), icu::Formattable(second), status);
    auto result = formatted.toString(status);
    if (U_FAILURE(status)) {
        throw std::runtime_error("Failed to format number range: " +
                                 std::string(u_errorName(status)));
    }
    return to_utf8(result);
}

[[nodiscard]] std::string I18n::currency(double val, const char16_t* iso_code) const {
    UErrorCode status = U_ZERO_ERROR;
    const icu::CurrencyUnit unit =
        iso_code ? icu::CurrencyUnit(iso_code, status) : impl_->local_currency;
    auto formatted = impl_->curr_fmt.unit(unit).formatDouble(val, status);
    return to_utf8(formatted.toString(status));
}

[[nodiscard]] std::string I18n::currencySymbol() const {
    UErrorCode status = U_ZERO_ERROR;
    int32_t symbol_length = 0;
    const UChar* symbol =
        ucurr_getName(impl_->local_currency.getISOCurrency(), impl_->locale.getName(),
                      UCURR_SYMBOL_NAME, nullptr, &symbol_length, &status);
    if (U_FAILURE(status) || symbol == nullptr) {
        throw std::runtime_error("Failed to determine currency symbol for locale '" +
                                 std::string(impl_->locale.getName()) + "': " +
                                 u_errorName(status));
    }
    return to_utf8(icu::UnicodeString(symbol, symbol_length));
}

[[nodiscard]] std::string I18n::date(std::chrono::system_clock::time_point tp) const {
    return format_chrono(impl_->date_fmt.get(), tp);
}

[[nodiscard]] std::string I18n::time(std::chrono::system_clock::time_point tp) const {
    return format_chrono(impl_->time_fmt.get(), tp);
}

[[nodiscard]] std::string I18n::datetime(std::chrono::system_clock::time_point tp) const {
    return format_chrono(impl_->datetime_fmt.get(), tp);
}

[[nodiscard]] std::string I18n::msg(MsgKey key_or_pattern) const {
    return msg(key_or_pattern, std::initializer_list<Arg>{});
}

[[nodiscard]] std::string I18n::msg(MsgKey key_or_pattern,
                                    std::initializer_list<Arg> args) const {
    UErrorCode status = U_ZERO_ERROR;
    icu::UnicodeString pattern;

    if (impl_->bundle) {
        const std::string key{key_or_pattern.key};
        pattern = impl_->bundle->getStringEx(key.c_str(), status);
    }
    if (!impl_->bundle || U_FAILURE(status)) {
        status = U_ZERO_ERROR;
        pattern = icu::UnicodeString::fromUTF8(key_or_pattern.default_msg);
    }

    icu::MessageFormat formatter(pattern, impl_->locale, status);
    std::vector<icu::UnicodeString> names;
    std::vector<icu::Formattable> values;
    names.reserve(args.size());
    values.reserve(args.size());

    for (const auto& arg : args) {
        names.push_back(icu::UnicodeString::fromUTF8(arg.name));
        values.push_back(to_formattable(arg.value));
    }

    icu::UnicodeString result;
    formatter.format(names.data(), values.data(), static_cast<int32_t>(args.size()), result,
                     status);
    return U_SUCCESS(status) ? to_utf8(result) : std::string(key_or_pattern.default_msg);
}

}  // namespace fuzzy_tipper
