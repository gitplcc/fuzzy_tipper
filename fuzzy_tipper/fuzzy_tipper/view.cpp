// Copyright (c) 2026 Pedro Luis Castedo Cepeda
//
// This software is released under the MIT License.
// https://opensource.org/licenses/MIT

module fuzzy_tipper.view;

namespace fuzzy_tipper {

void View::run(const CalculateHandler& onCalculate) {
    auto screen = ftxui::ScreenInteractive::TerminalOutput();
    auto interface = createInterface(onCalculate, screen);
    screen.Loop(interface);
}

auto View::createInterface(const CalculateHandler& onCalculate, ftxui::ScreenInteractive& screen)
    -> ftxui::Component {
    constexpr fuzzy_tipper::MsgKey CalcButtonCaption{"view_create_interface_form_calculate_button",
                                                     "Calculate"};
    constexpr fuzzy_tipper::MsgKey FormTitleCaption{"view_create_interface_form_title",
                                                    "Tip calculator"};
    constexpr fuzzy_tipper::MsgKey ServiceLabelCaption{"view_create_interface_form_service_label",
                                                       "Service: "};
    constexpr fuzzy_tipper::MsgKey MealLabelCaption{"view_create_interface_form_meal_label",
                                                    "Meal: "};
    constexpr fuzzy_tipper::MsgKey TotalLabelCaption{"view_create_interface_form_total_label",
                                                     "Total invoice: "};
    constexpr fuzzy_tipper::MsgKey InfoLabelCaption{"view_create_interface_form_info_label",
                                                    "Press Escape to exit."};

    const auto valorationRange = tr_.numberRange(0, 10);
    auto serviceInput = ftxui::Input(&serviceValue_, valorationRange);
    auto foodInput = ftxui::Input(&foodValue_, valorationRange);
    auto invoiceTotalInput = ftxui::Input(&invoiceTotalValue_, tr_.number(0.00));
    auto currencySuffix = ftxui::text(" " + tr_.currencySymbol());

    auto calculateButton = ftxui::Button(tr_.msg(CalcButtonCaption), [this, &onCalculate] {
        onCalculate(serviceValue_, foodValue_, invoiceTotalValue_);
    });
    auto form =
        ftxui::Container::Vertical({serviceInput, foodInput, invoiceTotalInput, calculateButton});
    auto renderer = ftxui::Renderer(form, [this, serviceInput, foodInput, invoiceTotalInput,
                                           currencySuffix, calculateButton, FormTitleCaption,
                                           ServiceLabelCaption, MealLabelCaption, TotalLabelCaption,
                                           InfoLabelCaption] {
        auto status = ftxui::text(status_);
        if (statusIsError_) {
            status = status | ftxui::color(ftxui::Color::Red);
        }

        return ftxui::vbox({
                   ftxui::text(tr_.msg(FormTitleCaption)) | ftxui::bold | ftxui::center,
                   ftxui::separator(),
                   ftxui::hbox({ftxui::text(tr_.msg(ServiceLabelCaption)), serviceInput->Render()}),
                   ftxui::hbox({ftxui::text(tr_.msg(MealLabelCaption)), foodInput->Render()}),
                   ftxui::hbox({ftxui::text(tr_.msg(TotalLabelCaption)),
                                invoiceTotalInput->Render(), currencySuffix}),
                   calculateButton->Render(),
                   status,
                   ftxui::text(tr_.msg(InfoLabelCaption)),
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
