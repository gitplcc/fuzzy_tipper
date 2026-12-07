cmake_minimum_required(VERSION 4.5.1)
project(fuzzy_tipper VERSION 1.0.0 LANGUAGES CXX)

list(APPEND CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/cmake")

include(CPM)

CPMAddPackage(
  URI "gh:fuzzylite/fuzzylite#fe62b61"
  OPTIONS
    "FL_BUILD_STATIC ON"
    "FL_BUILD_SHARED OFF"
    "FL_BUILD_CONSOLE OFF"
    "FL_BUILD_TESTS OFF"
    "FL_BUILD_EXAMPLES OFF"
)
add_library(fuzzylite::static ALIAS staticTarget)

CPMAddPackage(
  URI "gh:ArthurSonzogni/ftxui@7.0.3"
  OPTIONS
    "FTXUI_BUILD_MODULES ON"
    "FTXUI_ENABLE_INSTALL OFF"
)
target_compile_features(ftxui-modules PUBLIC cxx_std_23)

add_subdirectory(fuzzy_tipper)
