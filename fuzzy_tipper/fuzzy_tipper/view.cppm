// Copyright (c) 2026 Pedro Luis Castedo Cepeda
//
// This software is released under the MIT License.
// https://opensource.org/licenses/MIT

export module fuzzy_tipper.view;

import std;

import ftxui;

import fuzzy_tipper.config;
import fuzzy_tipper.i18n;

namespace fuzzy_tipper {

export class View {
 public:
    using CalculateHandler =
        std::function<void(std::string_view, std::string_view, std::string_view)>;

    View(const View&) = delete;
    auto operator=(const View&) -> View& = delete;
    View(View&&) = delete;
    auto operator=(View&&) -> View& = delete;

    explicit View(const I18n& tr) noexcept : tr_(tr) {}

    void run(const CalculateHandler& onCalculate);

    void setStatus(std::string status) {
        status_ = std::move(status);
        statusIsError_ = false;
    }

    void setErrorStatus(std::string status) {
        status_ = std::move(status);
        statusIsError_ = true;
    }

 private:
    auto createInterface(const CalculateHandler& onCalculate, ftxui::ScreenInteractive& screen)
        -> ftxui::Component;

    const I18n& tr_;
    std::string serviceValue_;
    std::string foodValue_;
    std::string invoiceTotalValue_;
    std::string status_;
    bool statusIsError_ = false;
};

}  // namespace fuzzy_tipper
