cmake_minimum_required(VERSION 4.5.1)
project(fuzzy_tipper VERSION 1.0.0 LANGUAGES CXX)

include(GNUInstallDirs)

list(APPEND CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/cmake")

include(CPM)
include(CMakeDependentOption)
include(FeatureSummary)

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

find_package(ICU 74.0 COMPONENTS uc i18n data io)
cmake_dependent_option(
    FUZZY_TIPPER_BUILD_WITH_ICU
    "Enable ICU support"
    ON
    "ICU_FOUND"
    OFF
)
if(FUZZY_TIPPER_BUILD_WITH_ICU)
  set(FUZZY_TIPPER_I18N_ENABLED true)
else()
  set(FUZZY_TIPPER_I18N_ENABLED false)
endif()
if(IS_ABSOLUTE "${CMAKE_INSTALL_BINDIR}")
  set(_fuzzy_tipper_install_bindir "${CMAKE_INSTALL_BINDIR}")
else()
  set(_fuzzy_tipper_install_bindir "${CMAKE_INSTALL_PREFIX}/${CMAKE_INSTALL_BINDIR}")
endif()
if(IS_ABSOLUTE "${CMAKE_INSTALL_DATADIR}")
  set(_fuzzy_tipper_install_datadir "${CMAKE_INSTALL_DATADIR}/fuzzy_tipper")
else()
  set(_fuzzy_tipper_install_datadir
    "${CMAKE_INSTALL_PREFIX}/${CMAKE_INSTALL_DATADIR}/fuzzy_tipper")
endif()
file(RELATIVE_PATH FUZZY_TIPPER_INSTALL_DATADIR_RELATIVE
  "${_fuzzy_tipper_install_bindir}"
  "${_fuzzy_tipper_install_datadir}"
)
set_package_properties(
  ICU
  PROPERTIES
    URL https://icu.unicode.org
    DESCRIPTION "International Components for Unicode"
    TYPE OPTIONAL
    PURPOSE "Enables app i18n support"
)

add_subdirectory(fuzzy_tipper)

configure_file(
    fuzzy_tipper/fuzzy_tipper/config/config.cppm.in
    generated/config.cppm
    @ONLY
)

add_feature_info(
  I18N_SUPPORT
  "${FUZZY_TIPPER_BUILD_WITH_ICU}"
  "fuzzy_tipper i18n support"
)

if(CMAKE_CONFIGURATION_TYPES)
  string(JOIN ", " _fuzzy_tipper_configurations ${CMAKE_CONFIGURATION_TYPES})
elseif(CMAKE_BUILD_TYPE)
  set(_fuzzy_tipper_configurations "${CMAKE_BUILD_TYPE}")
else()
  set(_fuzzy_tipper_configurations "Not specified")
endif()

get_target_property(_fuzzy_tipper_compile_features fuzzy_tipper COMPILE_FEATURES)

message(STATUS "")
message(STATUS "fuzzy_tipper configuration:")
message(STATUS "  CMake version: ${CMAKE_VERSION}")
message(STATUS "  Generator: ${CMAKE_GENERATOR}")
message(STATUS "  C++ compiler: ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}")
message(STATUS "  Required C++ features: ${_fuzzy_tipper_compile_features}")
message(STATUS "  Configuration(s): ${_fuzzy_tipper_configurations}")
message(STATUS "  Build directory: ${CMAKE_BINARY_DIR}")
feature_summary(WHAT ALL)
