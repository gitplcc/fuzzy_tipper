add_executable(fuzzy_tipper main.cpp)
target_sources(
    fuzzy_tipper PRIVATE
        FILE_SET CXX_MODULES FILES
            model.cppm
            presenter.cppm
            fuzzy_tipper.cppm
            view.cppm
)

target_compile_features(fuzzy_tipper PUBLIC cxx_std_23)
set_target_properties(fuzzy_tipper PROPERTIES CXX_EXTENSIONS OFF)
target_link_libraries(fuzzy_tipper
    PRIVATE
        fuzzylite::static
        ftxui::modules
)

# Copiar tipper.fll junto al ejecutable tras compilar
add_custom_command(TARGET fuzzy_tipper POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_SOURCE_DIR}/resources/tipper.fll"
        "$<TARGET_FILE_DIR:fuzzy_tipper>/tipper.fll"
    COMMENT "Copiando tipper.fll al directorio de salida..."
)
