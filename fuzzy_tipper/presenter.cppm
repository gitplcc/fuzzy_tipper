// Copyright (c) 2026 Pedro Luis Castedo Cepeda
//
// This software is released under the MIT License.
// https://opensource.org/licenses/MIT

export module fuzzy_tipper.presenter;

import fuzzy_tipper.model;
import fuzzy_tipper.view;

export import std;

namespace fuzzy_tipper {
namespace {

auto parseScore(std::string_view value, double& score) -> bool {
    const auto [end, error] = std::from_chars(value.data(), value.data() + value.size(), score);
    return error == std::errc{} && end == value.data() + value.size() && std::isfinite(score) &&
           score >= 0.0 && score <= 10.0;
}

}  // namespace

export class Presenter {
 public:
    Presenter(Model& model, View& view) noexcept : model_(model), view_(view) {}

    void run() {
        view_.run([this](std::string_view serviceValue, std::string_view foodValue) {
            double service;
            double food;
            if (!parseScore(serviceValue, service) || !parseScore(foodValue, food)) {
                view_.setStatus("Introduce dos numeros entre 0 y 10.");
                return;
            }

            view_.setStatus(
                "Propina calculada: " + std::to_string(model_.computeTip(service, food)) + "%");
        });
    }

 private:
    Model& model_;
    View& view_;
};

}  // namespace fuzzy_tipper
