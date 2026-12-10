// Copyright (c) 2026 Pedro Luis Castedo Cepeda
//
// This software is released under the MIT License.
// https://opensource.org/licenses/MIT

#include <cstdio>
#include <cstdlib>

import std;

import fuzzy_tipper;
import fuzzy_tipper.config;
import fuzzy_tipper.i18n;

int main(int argc, char* argv[]) {
    auto executableDirectory = std::filesystem::current_path();
    if (argc > 0 && argv[0] != nullptr) {
        executableDirectory = std::filesystem::absolute(argv[0]).parent_path();
    }
    auto dataDirectory = executableDirectory / fuzzy_tipper::config::InstallDataDirRelative;
    if (!std::filesystem::exists(dataDirectory / "tipper.fll")) {
        dataDirectory = executableDirectory;
    }
    const auto locale = fuzzy_tipper::getLocaleFromEnv();
    auto tr = [&] {
        if constexpr (fuzzy_tipper::config::I18nEnabled) {
            const auto resourceBundlePath = dataDirectory / "i18n" / "fuzzy_tipper.dat";
            const auto resourceBundlePathString = resourceBundlePath.string();
            return fuzzy_tipper::I18n::create(locale, resourceBundlePathString.c_str());
        } else {
            return fuzzy_tipper::I18n::create(locale);
        }
    }();
    if (!tr) {
        std::println(stderr, "Failed to initialize internationalization: {}", tr.error());
        return EXIT_FAILURE;
    }

    auto model = fuzzy_tipper::Model::create(dataDirectory / "tipper.fll", *tr);
    if (!model) {
        std::println(stderr, "{}", model.error());
        return EXIT_FAILURE;
    }

    fuzzy_tipper::View view{*tr};
    fuzzy_tipper::Presenter presenter{**model, view, *tr};
    presenter.run();

    return EXIT_SUCCESS;
}
