// Copyright (c) 2026 Pedro Luis Castedo Cepeda
//
// This software is released under the MIT License.
// https://opensource.org/licenses/MIT

export module fuzzy_tipper.i18n;

import std;

namespace fuzzy_tipper {

export struct MsgKey {
    std::string_view key;
    std::string_view default_msg;

    consteval MsgKey(std::string_view keyValue, std::string_view defaultMessage)
        : key(keyValue), default_msg(defaultMessage) {
        if (key.empty())
            throw "Translation key cannot be empty";
        for (char c : key) {
            const bool valid = (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_';
            if (!valid)
                throw "Key must be lowercase snake_case";
        }
    }
};

export struct Arg {
    using Value =
        std::variant<std::string, std::int64_t, double, std::chrono::system_clock::time_point>;

    std::string_view name;
    Value value;

    Arg(std::string_view n, std::string_view v) : name(n), value(std::string(v)) {}
    Arg(std::string_view n, int v) : name(n), value(static_cast<std::int64_t>(v)) {}
    Arg(std::string_view n, std::int64_t v) : name(n), value(v) {}
    Arg(std::string_view n, double v) : name(n), value(v) {}
    Arg(std::string_view n, std::chrono::system_clock::time_point tp) : name(n), value(tp) {}
};

export class I18n {
 public:
    [[nodiscard]] static auto create(std::string_view locale_tag = "",
                                     const char* resource_bundle_path = nullptr)
        -> std::expected<I18n, std::string>;

    ~I18n();
    I18n(I18n&&) noexcept;
    auto operator=(I18n&&) noexcept -> I18n&;
    I18n(const I18n&) = delete;
    auto operator=(const I18n&) -> I18n& = delete;

    // 1. Numbers (e.g., 1234567.89 -> "1.234.567,89")
    [[nodiscard]] std::string number(double val, int max_fraction_digits = 2) const;
    [[nodiscard]] std::string numberRange(double first, double second) const;

    // 2. Currency (uses the locale's currency unless an ISO code is provided)
    [[nodiscard]] std::string currency(double val, const char16_t* iso_code = nullptr) const;
    [[nodiscard]] std::string currencySymbol() const;

    // 3. Dates & Times from C++20/23 std::chrono::system_clock::time_point
    [[nodiscard]] std::string date(std::chrono::system_clock::time_point tp) const;
    [[nodiscard]] std::string time(std::chrono::system_clock::time_point tp) const;
    [[nodiscard]] std::string datetime(std::chrono::system_clock::time_point tp) const;

    // 4. Message translation and named argument substitution
    [[nodiscard]] std::string msg(MsgKey key_or_pattern) const;

    [[nodiscard]] std::string msg(MsgKey key_or_pattern,
                                  std::initializer_list<Arg> args) const;

 private:
    struct Impl;
    explicit I18n(std::string_view locale_tag, const char* resource_bundle_path);

    std::unique_ptr<Impl> impl_;
};

}  // namespace fuzzy_tipper
