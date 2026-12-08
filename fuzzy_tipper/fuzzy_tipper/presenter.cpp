// Copyright (c) 2026 Pedro Luis Castedo Cepeda
//
// This software is released under the MIT License.
// https://opensource.org/licenses/MIT

module fuzzy_tipper.presenter;

import fuzzy_tipper.model;
import fuzzy_tipper.view;
import std;

namespace fuzzy_tipper {

auto parseScore(std::string_view value, double& score) -> bool {
    std::istringstream input{std::string{value}};
    input >> std::noskipws;
    if (!(input >> score) || input.peek() != std::char_traits<char>::eof()) {
        return false;
    }

    return std::isfinite(score) && score >= 0.0 && score <= 10.0;
}

auto Presenter::run() -> void {
    view_.run([this](std::string_view serviceValue, std::string_view foodValue) {
        double service;
        double food;
        if (!parseScore(serviceValue, service) || !parseScore(foodValue, food)) {
            view_.setStatus("Introduce dos numeros entre 0 y 10.");
            return;
        }

        std::ostringstream result;
        result << "Propina calculada: " << model_.computeTip(service, food) << "%";
        view_.setStatus(result.str());
    });
}

}  // namespace fuzzy_tipper
