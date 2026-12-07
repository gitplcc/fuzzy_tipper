// Copyright (c) 2026 Pedro Luis Castedo Cepeda
//
// This software is released under the MIT License.
// https://opensource.org/licenses/MIT

export module fuzzy_tipper.view;

import ftxui;
export import std;

namespace fuzzy_tipper {

export class View {
 public:
    using CalculateHandler = std::function<void(std::string_view, std::string_view)>;

    View(const View&) = delete;
    auto operator=(const View&) -> View& = delete;
    View(View&&) = delete;
    auto operator=(View&&) -> View& = delete;

    static auto create() -> std::reference_wrapper<View> {
        static std::mutex mutex;
        static std::unique_ptr<View> instance;
        const std::lock_guard lock(mutex);

        if (!instance) {
            instance.reset(new View());
        }
        return std::ref(*instance);
    }

    void run(const CalculateHandler& onCalculate) {
        auto screen = ftxui::ScreenInteractive::TerminalOutput();
        auto interface = createInterface(onCalculate, screen);
        screen.Loop(interface);
    }

    void setStatus(std::string status) {
        status_ = std::move(status);
    }

 private:
    View() = default;

    auto createInterface(const CalculateHandler& onCalculate,
                         ftxui::ScreenInteractive& screen) -> ftxui::Component {
        auto serviceInput = ftxui::Input(&serviceValue_, "0-10");
        auto foodInput = ftxui::Input(&foodValue_, "0-10");
        auto calculateButton = ftxui::Button("Calcular", [this, &onCalculate] {
            onCalculate(serviceValue_, foodValue_);
        });

        auto form = ftxui::Container::Vertical({serviceInput, foodInput, calculateButton});
        auto renderer = ftxui::Renderer(form, [this, serviceInput, foodInput, calculateButton] {
            return ftxui::vbox({
                       ftxui::text("Calculadora de propinas"),
                       ftxui::separator(),
                       ftxui::hbox({ftxui::text("Servicio: "), serviceInput->Render()}),
                       ftxui::hbox({ftxui::text("Comida: "), foodInput->Render()}),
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

    std::string serviceValue_;
    std::string foodValue_;
    std::string status_;
};

}  // namespace fuzzy_tipper
