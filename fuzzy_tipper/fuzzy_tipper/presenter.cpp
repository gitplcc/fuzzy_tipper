// Copyright (c) 2026 Pedro Luis Castedo Cepeda
//
// This software is released under the MIT License.
// https://opensource.org/licenses/MIT

module fuzzy_tipper.presenter;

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
            constexpr MsgKey errorKey{
                "presenter_run_error_parse",
                "Enter scores from 0 to 10 and a non-negative invoice total."};
            view_.setErrorStatus(tr_.msg(errorKey));
            return;
        }

        const double tipPercentage = model_.computeTip(service, food);
        const double tipAmount = invoiceTotal * (tipPercentage / 100.0);
        const double totalWithTip = invoiceTotal + tipAmount;
        if (!std::isfinite(tipAmount) || !std::isfinite(totalWithTip)) {
            constexpr MsgKey errorKey{"presenter_run_error_total_too_big",
                                      "The invoice total is too large."};
            view_.setErrorStatus(tr_.msg(errorKey));
            return;
        }

        constexpr MsgKey resultKey{"presenter_run_total_msg",
                                   "Tip: {percent}% ({tip}). Total with tip: {total}"};
        view_.setStatus(tr_.msg(resultKey, {{"percent", tr_.number(tipPercentage)},
                                            {"tip", tr_.currency(tipAmount)},
                                            {"total", tr_.currency(totalWithTip)}}));
    });
}

}  // namespace fuzzy_tipper
