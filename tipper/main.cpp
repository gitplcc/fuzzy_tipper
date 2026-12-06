// Copyright (c) 2026 Pedro Luis Castedo Cepeda
//
// This software is released under the MIT License.
// https://opensource.org/licenses/MIT

#include <fl/Headers.h>
#include <cstdlib>
#include <iostream>
#include <memory>

int main() {
    std::unique_ptr<fl::Engine> engine {fl::FllImporter().fromFile("tipper.fll")};

    std::string status;
    if (!engine->isReady(&status)) {
        std::cerr << "Error en el motor fuzzy:\n" << status << std::endl;
        return EXIT_FAILURE;
    }

    auto* service = engine->getInputVariable("service");
    auto* food = engine->getInputVariable("food");
    auto* tip = engine->getOutputVariable("tip");

    service->setValue(7.5);
    food->setValue(8.0);
    engine->process();

    std::cout << "Propina calculada: " << tip->getValue() << "%" << std::endl;

    return EXIT_SUCCESS;
}
