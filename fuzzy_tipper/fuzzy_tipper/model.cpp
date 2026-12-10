// Copyright (c) 2026 Pedro Luis Castedo Cepeda
//
// This software is released under the MIT License.
// https://opensource.org/licenses/MIT

module;

#include <fl/Headers.h>

#include <cassert>

module fuzzy_tipper.model;

namespace fuzzy_tipper {

auto Model::create(const std::filesystem::path& fllPath, const I18n& tr)
    -> std::expected<std::unique_ptr<Model>, std::string> {
    std::unique_ptr<fl::Engine> engine;
    try {
        engine.reset(fl::FllImporter().fromFile(fllPath.string()));
    } catch (const fl::Exception& exception) {
        constexpr MsgKey errorKey{"model_create_error_load_engine",
                                  "Error loading engine: {what}"};
        return std::unexpected(tr.msg(errorKey, {{"what", exception.what()}}));
    }

    if (!engine) {
        constexpr MsgKey errorKey{"model_create_error_cant_create_engine",
                                  "Error loading engine: could not create it."};
        return std::unexpected(tr.msg(errorKey));
    }

    try {
        auto* service = engine->getInputVariable("service");
        auto* food = engine->getInputVariable("food");
        auto* tip = engine->getOutputVariable("tip");
        return std::unique_ptr<Model>(new Model(std::move(engine), service, food, tip, tr));
    } catch (const fl::Exception& exception) {
        constexpr MsgKey errorKey{"model_create_error_cant_create_model",
                                  "Error creating model: {what}"};
        return std::unexpected(tr.msg(errorKey, {{"what", exception.what()}}));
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
