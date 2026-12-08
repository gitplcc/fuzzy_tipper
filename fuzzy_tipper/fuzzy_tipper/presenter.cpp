// Copyright (c) 2026 Pedro Luis Castedo Cepeda
//
// This software is released under the MIT License.
// https://opensource.org/licenses/MIT

module fuzzy_tipper.presenter;

import fuzzy_tipper.model;
import fuzzy_tipper.view;
import std;

namespace fuzzy_tipper {

auto parseNumber(std::string_view value, double& number) -> bool {
    std::istringstream input{std::string{value}};
    input.imbue(std::locale::classic());
    input >> std::noskipws;
    if (!(input >> number) || input.peek() != std::char_traits<char>::eof()) {
        return false;
    }

    return std::isfinite(number);
}

auto parseScore(std::string_view value, double& score) -> bool {
    return parseNumber(value, score) && score >= 0.0 && score <= 10.0;
}

auto Presenter::run() -> void {
    view_.run([this](std::string_view serviceValue, std::string_view foodValue,
                     std::string_view invoiceTotalValue) {
        double service;
        double food;
        double invoiceTotal;
        if (!parseScore(serviceValue, service) || !parseScore(foodValue, food) ||
            !parseNumber(invoiceTotalValue, invoiceTotal) || invoiceTotal < 0.0) {
            view_.setStatus(
                "Introduce puntuaciones entre 0 y 10 y un total de factura no negativo.");
            return;
        }

        const double tipPercentage = model_.computeTip(service, food);
        const double tipAmount = invoiceTotal * (tipPercentage / 100.0);
        const double totalWithTip = invoiceTotal + tipAmount;
        if (!std::isfinite(tipAmount) || !std::isfinite(totalWithTip)) {
            view_.setStatus("El total de factura es demasiado grande.");
            return;
        }

        std::ostringstream result;
        result.imbue(std::locale::classic());
        result << std::fixed << std::setprecision(2) << "Propina: " << tipPercentage << "% ("
               << tipAmount << "). Total con propina: " << totalWithTip;
        view_.setStatus(result.str());
    });
}

}  // namespace fuzzy_tipper
