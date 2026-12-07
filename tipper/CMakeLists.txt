add_executable(tipper main.cpp)
target_sources(
    tipper PRIVATE
        FILE_SET CXX_MODULES FILES
            model.cppm
            presenter.cppm
            tipper.cppm
            view.cppm
)

target_compile_features(tipper PUBLIC cxx_std_23)
set_target_properties(tipper PROPERTIES CXX_EXTENSIONS OFF)
target_link_libraries(tipper
    PRIVATE
        fuzzylite::static
        ftxui::modules
)

# Copiar tipper.fll junto al ejecutable tras compilar
add_custom_command(TARGET tipper POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_SOURCE_DIR}/resources/tipper.fll"
        "$<TARGET_FILE_DIR:tipper>/tipper.fll"
    COMMENT "Copiando tipper.fll al directorio de salida..."
)
