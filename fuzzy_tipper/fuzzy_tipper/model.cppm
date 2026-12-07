// Copyright (c) 2026 Pedro Luis Castedo Cepeda
//
// This software is released under the MIT License.
// https://opensource.org/licenses/MIT

module;

#include <fl/Headers.h>

#include <cassert>

export module fuzzy_tipper.model;

import fuzzy_tipper.config;
import std;

namespace fuzzy_tipper {

export class Model {
 public:
    Model(const Model&) = delete;
    auto operator=(const Model&) -> Model& = delete;
    Model(Model&&) = delete;
    auto operator=(Model&&) -> Model& = delete;

    static auto create(const std::filesystem::path& fllPath)
        -> std::expected<std::reference_wrapper<Model>, std::string>;

    auto computeTip(double service, double food) -> double;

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
