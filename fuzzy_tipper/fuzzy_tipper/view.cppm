// Copyright (c) 2026 Pedro Luis Castedo Cepeda
//
// This software is released under the MIT License.
// https://opensource.org/licenses/MIT

export module fuzzy_tipper.view;

import fuzzy_tipper.config;
import ftxui;
import std;

namespace fuzzy_tipper {

export class View {
 public:
    using CalculateHandler =
        std::function<void(std::string_view, std::string_view, std::string_view)>;

    View(const View&) = delete;
    auto operator=(const View&) -> View& = delete;
    View(View&&) = delete;
    auto operator=(View&&) -> View& = delete;

    static auto create() -> std::reference_wrapper<View>;

    void run(const CalculateHandler& onCalculate);

    void setStatus(std::string status) {
        status_ = std::move(status);
    }

 private:
    View() = default;

    auto createInterface(const CalculateHandler& onCalculate, ftxui::ScreenInteractive& screen)
        -> ftxui::Component;

    std::string serviceValue_;
    std::string foodValue_;
    std::string invoiceTotalValue_;
    std::string status_;
};

}  // namespace fuzzy_tipper
