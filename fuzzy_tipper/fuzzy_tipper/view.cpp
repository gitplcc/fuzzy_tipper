// Copyright (c) 2026 Pedro Luis Castedo Cepeda
//
// This software is released under the MIT License.
// https://opensource.org/licenses/MIT

module fuzzy_tipper.view;

import ftxui;
import std;

namespace fuzzy_tipper {

auto View::create() -> std::reference_wrapper<View> {
    static std::mutex mutex;
    static std::unique_ptr<View> instance;
    const std::lock_guard lock(mutex);

    if (!instance) {
        instance.reset(new View());
    }
    return std::ref(*instance);
}

void View::run(const CalculateHandler& onCalculate) {
    auto screen = ftxui::ScreenInteractive::TerminalOutput();
    auto interface = createInterface(onCalculate, screen);
    screen.Loop(interface);
}

auto View::createInterface(const CalculateHandler& onCalculate, ftxui::ScreenInteractive& screen)
    -> ftxui::Component {
    auto serviceInput = ftxui::Input(&serviceValue_, "0-10");
    auto foodInput = ftxui::Input(&foodValue_, "0-10");
    auto invoiceTotalInput = ftxui::Input(&invoiceTotalValue_, "0.00");
    auto calculateButton =
        ftxui::Button("Calcular", [this, &onCalculate] {
            onCalculate(serviceValue_, foodValue_, invoiceTotalValue_);
        });

    auto form =
        ftxui::Container::Vertical({serviceInput, foodInput, invoiceTotalInput, calculateButton});
    auto renderer = ftxui::Renderer(
        form, [this, serviceInput, foodInput, invoiceTotalInput, calculateButton] {
            return ftxui::vbox({
                       ftxui::text("Calculadora de propinas"),
                       ftxui::separator(),
                       ftxui::hbox({ftxui::text("Servicio: "), serviceInput->Render()}),
                       ftxui::hbox({ftxui::text("Comida: "), foodInput->Render()}),
                       ftxui::hbox({ftxui::text("Total factura: "), invoiceTotalInput->Render()}),
                       calculateButton->Render(),
                       ftxui::text(status_),
                       ftxui::text("Pulsa Escape para salir."),
                   }) |
                   ftxui::border;
        });

    return ftxui::CatchEvent(renderer, [&screen](ftxui::Event event) {
        if (event == ftxui::Event::Escape) {
            screen.Exit();
            return true;
        }
        return false;
    });
}

}  // namespace fuzzy_tipper
