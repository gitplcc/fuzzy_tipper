add_executable(fuzzy_tipper main.cpp)
target_sources(fuzzy_tipper
    PRIVATE FILE_SET CXX_MODULES
        BASE_DIRS
            "${CMAKE_CURRENT_SOURCE_DIR}"
            "${CMAKE_BINARY_DIR}/generated"
        FILES
            "${CMAKE_BINARY_DIR}/generated/config.cppm"
            fuzzy_tipper/fuzzy_tipper.cppm
            fuzzy_tipper/model.cppm
            fuzzy_tipper/presenter.cppm
            fuzzy_tipper/view.cppm
    PRIVATE
        fuzzy_tipper/model.cpp
        fuzzy_tipper/presenter.cpp
        fuzzy_tipper/view.cpp
)

target_compile_features(fuzzy_tipper PUBLIC cxx_std_23)
set_target_properties(fuzzy_tipper PROPERTIES CXX_EXTENSIONS OFF)
target_link_libraries(fuzzy_tipper
    PRIVATE
        fuzzylite::static
        ftxui::modules
)
if (FUZZY_TIPPER_BUILD_WITH_ICU)
    target_compile_definitions(fuzzy_tipper PRIVATE FUZZY_TIPPER_BUILD_WITH_ICU=1)
    target_link_libraries(fuzzy_tipper
    PRIVATE
        ICU::uc
        ICU::i18n
        ICU::data
        ICU::io
)
endif()

# Copiar tipper.fll junto al ejecutable tras compilar
add_custom_command(TARGET fuzzy_tipper POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_SOURCE_DIR}/resources/tipper.fll"
        "$<TARGET_FILE_DIR:fuzzy_tipper>/tipper.fll"
    COMMENT "Copiando tipper.fll al directorio de salida..."
)
