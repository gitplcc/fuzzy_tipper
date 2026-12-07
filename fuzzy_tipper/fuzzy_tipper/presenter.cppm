// Copyright (c) 2026 Pedro Luis Castedo Cepeda
//
// This software is released under the MIT License.
// https://opensource.org/licenses/MIT

export module fuzzy_tipper.presenter;

import fuzzy_tipper.config;
import fuzzy_tipper.model;
import fuzzy_tipper.view;
import std;

namespace fuzzy_tipper {

export class Presenter {
 public:
    Presenter(Model& model, View& view) noexcept : model_(model), view_(view) {}

    auto run() -> void;

 private:
    Model& model_;
    View& view_;
};

}  // namespace fuzzy_tipper
