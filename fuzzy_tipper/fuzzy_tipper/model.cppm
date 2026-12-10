// Copyright (c) 2026 Pedro Luis Castedo Cepeda
//
// This software is released under the MIT License.
// https://opensource.org/licenses/MIT

module;

#include <fl/Headers.h>

#include <cassert>

export module fuzzy_tipper.model;

import std;

import fuzzy_tipper.config;
import fuzzy_tipper.i18n;

namespace fuzzy_tipper {

export class Model {
 public:
    Model(const Model&) = delete;
    auto operator=(const Model&) -> Model& = delete;
    Model(Model&&) = delete;
    auto operator=(Model&&) -> Model& = delete;

    static auto create(const std::filesystem::path& fllPath, const I18n& tr)
        -> std::expected<std::unique_ptr<Model>, std::string>;

    auto computeTip(double service, double food) -> double;

 private:
    Model(std::unique_ptr<fl::Engine> engine, fl::InputVariable* service, fl::InputVariable* food,
          fl::OutputVariable* tip, const I18n& tr) noexcept
        : engine_(std::move(engine)), service_(service), food_(food), tip_(tip), tr_(tr) {}

    std::unique_ptr<fl::Engine> engine_;
    fl::InputVariable* service_;
    fl::InputVariable* food_;
    fl::OutputVariable* tip_;
    const I18n& tr_;
};

}  // namespace fuzzy_tipper
