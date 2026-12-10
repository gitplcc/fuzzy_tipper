// Copyright (c) 2026 Pedro Luis Castedo Cepeda
//
// This software is released under the MIT License.
// https://opensource.org/licenses/MIT

module fuzzy_tipper.i18n;

namespace fuzzy_tipper {

struct I18n::Impl {
    explicit Impl(std::string_view locale_tag)
        : locale(locale_tag.empty() ? std::locale("")
                                    : std::locale(std::string(locale_tag).c_str())) {}

    std::locale locale;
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
    : impl_(std::make_unique<Impl>(locale_tag)) {
    static_cast<void>(resource_bundle_path);
}

I18n::~I18n() = default;
I18n::I18n(I18n&&) noexcept = default;
auto I18n::operator=(I18n&&) noexcept -> I18n& = default;

[[nodiscard]] std::string I18n::number(double val, int max_fraction_digits) const {
    if (max_fraction_digits < 0) {
        throw std::invalid_argument("Maximum fraction digits cannot be negative.");
    }

    auto formatted = std::format(impl_->locale, "{:.{}Lf}", val, max_fraction_digits);
    if (max_fraction_digits > 0) {
        while (formatted.ends_with('0')) {
            formatted.pop_back();
        }
        const auto decimal_point =
            std::use_facet<std::numpunct<char>>(impl_->locale).decimal_point();
        if (formatted.ends_with(decimal_point)) {
            formatted.pop_back();
        }
    }
    return formatted;
}

[[nodiscard]] std::string I18n::numberRange(double first, double second) const {
    return number(first, 0) + "-" + number(second, 0);
}

[[nodiscard]] std::string I18n::currency(double val, const char16_t* iso_code) const {
    if (iso_code != nullptr) {
        std::string currency_code;
        while (*iso_code != u'\0') {
            if (*iso_code < u'A' || *iso_code > u'Z') {
                throw std::invalid_argument("Currency code must contain uppercase ASCII letters.");
            }
            currency_code.push_back(static_cast<char>(*iso_code));
            ++iso_code;
        }
        if (currency_code.size() != 3) {
            throw std::invalid_argument("Currency code must contain exactly three letters.");
        }
        return number(val) + " " + currency_code;
    }

    const auto& currency_facet = std::use_facet<std::moneypunct<char>>(impl_->locale);
    if (currency_facet.curr_symbol().empty()) {
        return number(val) + " " + currencySymbol();
    }

    std::ostringstream formatted;
    formatted.imbue(impl_->locale);
    formatted << std::put_money(static_cast<long double>(val));
    if (!formatted) {
        throw std::runtime_error("Failed to format localized currency.");
    }
    return formatted.str();
}

[[nodiscard]] std::string I18n::currencySymbol() const {
    const auto& currency_facet = std::use_facet<std::moneypunct<char>>(impl_->locale);
    if (currency_facet.curr_symbol().empty()) {
        return "€";
    }
    return currency_facet.curr_symbol();
}

[[nodiscard]] std::string I18n::date(std::chrono::system_clock::time_point tp) const {
    return std::format(impl_->locale, "{:L%x}", tp);
}

[[nodiscard]] std::string I18n::time(std::chrono::system_clock::time_point tp) const {
    return std::format(impl_->locale, "{:L%X}", tp);
}

[[nodiscard]] std::string I18n::datetime(std::chrono::system_clock::time_point tp) const {
    return std::format(impl_->locale, "{:L%c}", tp);
}

[[nodiscard]] std::string I18n::msg(MsgKey key_or_pattern) const {
    return msg(key_or_pattern, std::initializer_list<Arg>{});
}

[[nodiscard]] std::string I18n::msg(MsgKey key_or_pattern,
                                    std::initializer_list<Arg> args) const {
    std::string result{key_or_pattern.default_msg};
    for (const auto& arg : args) {
        const auto token = std::format("{{{}}}", arg.name);
        const auto replacement = std::visit(
            [this](const auto& value) -> std::string {
                using ValueType = std::decay_t<decltype(value)>;
                if constexpr (std::same_as<ValueType, std::string>) {
                    return value;
                } else if constexpr (std::same_as<ValueType, std::int64_t>) {
                    return std::format(impl_->locale, "{:L}", value);
                } else if constexpr (std::same_as<ValueType, double>) {
                    return number(value);
                } else {
                    return date(value);
                }
            },
            arg.value);

        std::size_t position = 0;
        while ((position = result.find(token, position)) != std::string::npos) {
            result.replace(position, token.size(), replacement);
            position += replacement.size();
        }
    }
    return result;
}

}  // namespace fuzzy_tipper
