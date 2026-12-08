// Copyright (c) 2026 Pedro Luis Castedo Cepeda
//
// This software is released under the MIT License.
// https://opensource.org/licenses/MIT

module;

#include <fl/Headers.h>

#include <cassert>

module fuzzy_tipper.model;

import std;

namespace fuzzy_tipper {

class ScopedGlobalLocale {
 public:
    explicit ScopedGlobalLocale(const std::locale& locale)
        : previous_{std::locale::global(locale)} {}

    ~ScopedGlobalLocale() {
        std::locale::global(previous_);
    }

    ScopedGlobalLocale(const ScopedGlobalLocale&) = delete;
    auto operator=(const ScopedGlobalLocale&) -> ScopedGlobalLocale& = delete;

 private:
    std::locale previous_;
};

auto Model::create(const std::filesystem::path& fllPath)
    -> std::expected<std::reference_wrapper<Model>, std::string> {
    static std::mutex mutex;
    static std::unique_ptr<Model> instance;
    const std::lock_guard lock(mutex);

    if (instance) {
        return std::ref(*instance);
    }

    std::unique_ptr<fl::Engine> engine;
    try {
        const ScopedGlobalLocale fllLocale{std::locale::classic()};
        engine.reset(fl::FllImporter().fromFile(fllPath.string()));
    } catch (const fl::Exception& exception) {
        return std::unexpected(std::string("Error al cargar el motor: ") + exception.what());
    }

    if (!engine) {
        return std::unexpected("Error al cargar el motor: no se pudo crear.");
    }

    try {
        auto* service = engine->getInputVariable("service");
        auto* food = engine->getInputVariable("food");
        auto* tip = engine->getOutputVariable("tip");
        instance.reset(new Model(std::move(engine), service, food, tip));
        return std::ref(*instance);
    } catch (const fl::Exception& exception) {
        return std::unexpected(std::string("Error al crear el modelo: ") + exception.what());
    }
}

auto Model::computeTip(double service, double food) -> double {
    assert(service_ != nullptr && food_ != nullptr && tip_ != nullptr);

    assert(service >= service_->getMinimum() && service <= service_->getMaximum());
    assert(food >= food_->getMinimum() && food <= food_->getMaximum());

    service_->setValue(service);
    food_->setValue(food);
    engine_->process();
    return tip_->getValue();
}

}  // namespace fuzzy_tipper
