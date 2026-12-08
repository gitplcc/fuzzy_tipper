// Copyright (c) 2026 Pedro Luis Castedo Cepeda
//
// This software is released under the MIT License.
// https://opensource.org/licenses/MIT

#include <cstdlib>

import fuzzy_tipper.config;
import fuzzy_tipper;
import std;

[[nodiscard]] auto getLocaleFromEnv() -> std::string {
    if constexpr (fuzzy_tipper::config::I18nEnabled) {
        constexpr std::array<std::string_view, 3> EnvVarNames{"LC_ALL", "LC_MESSAGES", "LANG"};
        std::string LocaleName;
        for (auto EnvVarName : EnvVarNames) {
            if (auto rslt = fuzzy_tipper::getEnv(EnvVarName)) {
                LocaleName = *rslt;
                break;
            }
        }

        if (LocaleName.empty()) {
            const auto& locale{icu::Locale::getDefault()};
            //, while (icu::Locale::getDefault().isBogus()) {
            std::cerr << "No se pudo determinar la configuración regional predeterminada."
                      << std::endl;
            LocaleName = std::string{"C"};
        }

        // icu::Locale::getDefault(), while (icu::Locale::getDefault().isBogus()) {
        //     std::cerr << "Error al obtener la configuración regional predeterminada." <<
        //     std::endl; return std::string{"es_ES.UTF-8"};
        // }
        return LocaleName;
    } else {
        return std::string{"C"};
    }
}

int main() {
    // Keep the runtime character encoding for FTXUI while localizing numeric stream facets.
    try {
        const std::locale userLocale("");
        const std::locale appLocale{userLocale, std::locale::classic(), std::locale::ctype};
        std::locale::global(appLocale);
    } catch (const std::runtime_error&) {
        // Fallback if the system's locale string isn't supported by the C++ runtime
        std::locale::global(std::locale::classic());
    }
    std::cout.imbue(std::locale());
    std::cerr.imbue(std::locale());

    if constexpr (fuzzy_tipper::config::I18nEnabled) {
        std::println("Configuración regional predeterminada: {}", getLocaleFromEnv());
    }

    auto model = fuzzy_tipper::Model::create(std::filesystem::path{"tipper.fll"});
    if (!model) {
        std::cerr << model.error() << std::endl;
        return EXIT_FAILURE;
    }

    auto view = fuzzy_tipper::View::create();
    fuzzy_tipper::Presenter presenter{model->get(), view.get()};
    presenter.run();

    return EXIT_SUCCESS;
}
