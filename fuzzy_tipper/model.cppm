// Copyright (c) 2026 Pedro Luis Castedo Cepeda
//
// This software is released under the MIT License.
// https://opensource.org/licenses/MIT

module;

#include <fl/Headers.h>

#include <cassert>

export module fuzzy_tipper.model;

export import std;

namespace fuzzy_tipper {

export class Model {
 public:
    Model(const Model&) = delete;
    auto operator=(const Model&) -> Model& = delete;
    Model(Model&&) = delete;
    auto operator=(Model&&) -> Model& = delete;

    static auto create(std::unique_ptr<fl::Engine> engine)
        -> std::expected<std::reference_wrapper<Model>, std::string> {
        static std::mutex mutex;
        static std::unique_ptr<Model> instance;
        const std::lock_guard lock(mutex);

        // The first successful call's engine backs the singleton.
        if (instance) {
            return std::ref(*instance);
        }

        if (!engine) {
            return std::unexpected("Cannot create Model without an engine");
        }

        try {
            auto* service = engine->getInputVariable("service");
            auto* food = engine->getInputVariable("food");
            auto* tip = engine->getOutputVariable("tip");
            instance.reset(new Model(std::move(engine), service, food, tip));
            return std::ref(*instance);
        } catch (const fl::Exception& exception) {
            return std::unexpected(std::string(exception.what()));
        }
    }

    double computeTip(double service, double food) {
        assert(service_ != nullptr && food_ != nullptr && tip_ != nullptr);

        assert(service >= service_->getMinimum() && service <= service_->getMaximum());
        assert(food >= food_->getMinimum() && food <= food_->getMaximum());

        service_->setValue(service);
        food_->setValue(food);
        engine_->process();
        return tip_->getValue();
    }

 private:
    Model(std::unique_ptr<fl::Engine> engine, fl::InputVariable* service, fl::InputVariable* food,
          fl::OutputVariable* tip) noexcept
        : engine_(std::move(engine)), service_(service), food_(food), tip_(tip) {}

    std::unique_ptr<fl::Engine> engine_;
    fl::InputVariable* service_;
    fl::InputVariable* food_;
    fl::OutputVariable* tip_;
};

}  // namespace fuzzy_tipper
