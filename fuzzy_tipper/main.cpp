// Copyright (c) 2026 Pedro Luis Castedo Cepeda
//
// This software is released under the MIT License.
// https://opensource.org/licenses/MIT

#include <cstdlib>

import fuzzy_tipper;
import std;

int main() {
   auto model = fuzzy_tipper::Model::create(std::filesystem::path{"tipper.fll"});
    if (!model) {
        std::cerr << "Error al crear el modelo: " << model.error() << std::endl;
        return EXIT_FAILURE;
    }

    auto view = fuzzy_tipper::View::create();
    fuzzy_tipper::Presenter presenter{model->get(), view.get()};
    presenter.run();

    return EXIT_SUCCESS;
}
