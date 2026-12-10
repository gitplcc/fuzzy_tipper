// Copyright (c) 2026 Pedro Luis Castedo Cepeda
//
// This software is released under the MIT License.
// https://opensource.org/licenses/MIT

export module fuzzy_tipper.utils;

import std;

import fuzzy_tipper.config;

namespace fuzzy_tipper {

export [[nodiscard]] auto getEnv(std::string_view name) -> std::optional<std::string> {
    if (const char* val = std::getenv(std::string(name).c_str())) {
        return std::string(val);
    }
    return std::nullopt;
}

export [[nodiscard]] auto getLocaleFromEnv() -> std::string {
    constexpr std::array<std::string_view, 3> EnvVarNames{"LC_ALL", "LC_MESSAGES", "LANG"};
    for (const auto EnvVarName : EnvVarNames) {
        if (const auto locale = fuzzy_tipper::getEnv(EnvVarName); locale && !locale->empty()) {
            return *locale;
        }
    }
    return {};
}

}  // namespace fuzzy_tipper
