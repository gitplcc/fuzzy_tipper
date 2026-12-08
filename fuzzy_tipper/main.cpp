// Copyright (c) 2026 Pedro Luis Castedo Cepeda
//
// This software is released under the MIT License.
// https://opensource.org/licenses/MIT

#include <fl/Headers.h>

import fuzzy_tipper;
import std;

int main() {
    std::unique_ptr<fl::Engine> engine;
    try {
        engine.reset(fl::FllImporter().fromFile("tipper.fll"));
    } catch (const fl::Exception& exception) {
        std::cerr << "Error al cargar el motor: " << exception.what() << std::endl;
        return EXIT_FAILURE;
    }

    if (!engine) {
        std::cerr << "Error al cargar el motor: no se pudo crear." << std::endl;
        return EXIT_FAILURE;
    }

    auto model = fuzzy_tipper::Model::create(std::filesystem::path("tipper.fll"));
    if (!model) {
        std::cerr << "Error al crear el modelo: " << model.error() << std::endl;
        return EXIT_FAILURE;
    }

    auto view = fuzzy_tipper::View::create();
    fuzzy_tipper::Presenter presenter{model->get(), view.get()};
    presenter.run();

    return EXIT_SUCCESS;
}
