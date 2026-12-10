// Copyright (c) 2026 Pedro Luis Castedo Cepeda
//
// This software is released under the MIT License.
// https://opensource.org/licenses/MIT

export module fuzzy_tipper.presenter;

import std;

import fuzzy_tipper.config;
import fuzzy_tipper.i18n;
import fuzzy_tipper.model;
import fuzzy_tipper.view;

namespace fuzzy_tipper {

export class Presenter {
 public:
    Presenter(Model& model, View& view, const I18n& tr) noexcept
        : model_(model), view_(view), tr_(tr) {}

    auto run() -> void;

 private:
    Model& model_;
    View& view_;
    const I18n& tr_;
};

}  // namespace fuzzy_tipper
