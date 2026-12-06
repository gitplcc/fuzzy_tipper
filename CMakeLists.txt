cmake_minimum_required(VERSION 4.0)
project(tipper VERSION 1.0.0 LANGUAGES CXX)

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

add_subdirectory(tipper)
