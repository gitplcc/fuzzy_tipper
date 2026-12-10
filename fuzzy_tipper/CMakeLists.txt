add_executable(fuzzy_tipper main.cpp)
target_sources(fuzzy_tipper
    PRIVATE FILE_SET CXX_MODULES
        BASE_DIRS
            "${CMAKE_CURRENT_SOURCE_DIR}"
            "${CMAKE_BINARY_DIR}/generated"
        FILES
            "${CMAKE_BINARY_DIR}/generated/config.cppm"
            fuzzy_tipper/fuzzy_tipper.cppm
            fuzzy_tipper/i18n.cppm
            fuzzy_tipper/model.cppm
            fuzzy_tipper/presenter.cppm
            fuzzy_tipper/utils.cppm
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
    target_sources(fuzzy_tipper PRIVATE fuzzy_tipper/i18n.cpp)
    target_link_libraries(fuzzy_tipper
    PRIVATE
        ICU::uc
        ICU::i18n
        ICU::data
        ICU::io
    )

    set(RES_SRC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/locales")
    set(RES_DIR "${CMAKE_CURRENT_BINARY_DIR}/i18n")
    set(RES_PACKAGE_LIST "${RES_DIR}/fuzzy_tipper.lst")
    set(RES_PACKAGE_FILE "${RES_DIR}/fuzzy_tipper.dat")
    file(GLOB RES_SRC_FILES CONFIGURE_DEPENDS "${RES_SRC_DIR}/*.txt")
    if(NOT RES_SRC_FILES)
        message(FATAL_ERROR "No ICU translation files found in ${RES_SRC_DIR}")
    endif()

    set(RES_OUT_FILES)
    set(RES_PACKAGE_LIST_CONTENT "")
    foreach(RES_SRC_FILE IN LISTS RES_SRC_FILES)
        get_filename_component(RES_LOCALE "${RES_SRC_FILE}" NAME_WE)
        set(RES_OUT_FILE "${RES_DIR}/${RES_LOCALE}.res")
        list(APPEND RES_OUT_FILES "${RES_OUT_FILE}")
        string(APPEND RES_PACKAGE_LIST_CONTENT "${RES_LOCALE}.res\n")
        add_custom_command(
            OUTPUT "${RES_OUT_FILE}"
            COMMAND "${ICU_GENRB_EXECUTABLE}"
                --encoding UTF-8
                --sourcedir "${RES_SRC_DIR}"
                --destdir "${RES_DIR}"
                "${RES_LOCALE}.txt"
            DEPENDS "${RES_SRC_FILE}"
            COMMENT "Compiling ICU resource bundle ${RES_LOCALE}"
            VERBATIM
        )
    endforeach()
    file(GENERATE OUTPUT "${RES_PACKAGE_LIST}" CONTENT "${RES_PACKAGE_LIST_CONTENT}")

    get_filename_component(ICU_TOOL_DIR "${ICU_GENRB_EXECUTABLE}" DIRECTORY)
    set(ICU_PKGDATA_EXECUTABLE "${ICU_TOOL_DIR}/pkgdata${CMAKE_EXECUTABLE_SUFFIX}")
    if(NOT EXISTS "${ICU_PKGDATA_EXECUTABLE}")
        message(FATAL_ERROR "ICU pkgdata tool was not found: ${ICU_PKGDATA_EXECUTABLE}")
    endif()
    add_custom_command(
        OUTPUT "${RES_PACKAGE_FILE}"
        COMMAND "${ICU_PKGDATA_EXECUTABLE}"
            --name fuzzy_tipper
            --mode common
            --sourcedir "${RES_DIR}"
            --destdir "${RES_DIR}"
            --tempdir "${RES_DIR}"
            "${RES_PACKAGE_LIST}"
        DEPENDS ${RES_OUT_FILES} "${RES_PACKAGE_LIST}"
        COMMENT "Packaging ICU resource bundle"
        VERBATIM
    )
    set_source_files_properties("${RES_PACKAGE_FILE}" PROPERTIES HEADER_FILE_ONLY TRUE)
    target_sources(fuzzy_tipper PRIVATE "${RES_PACKAGE_FILE}")
    add_custom_command(TARGET fuzzy_tipper POST_BUILD
        COMMAND "${CMAKE_COMMAND}" -E make_directory
            "$<TARGET_FILE_DIR:fuzzy_tipper>/i18n"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            "${RES_PACKAGE_FILE}"
            "$<TARGET_FILE_DIR:fuzzy_tipper>/i18n/fuzzy_tipper.dat"
        COMMENT "Copying ICU resource package..."
    )
else()
    target_sources(fuzzy_tipper PRIVATE fuzzy_tipper/i18n_std.cpp)
endif()

# Copiar tipper.fll junto al ejecutable tras compilar
add_custom_command(TARGET fuzzy_tipper POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/resources/tipper.fll"
        "$<TARGET_FILE_DIR:fuzzy_tipper>/tipper.fll"
    COMMENT "Copiando tipper.fll al directorio de salida..."
)

install(TARGETS fuzzy_tipper
    RUNTIME_DEPENDENCY_SET fuzzy_tipper_runtime_dependencies
    RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}"
)
if(WIN32)
    file(TO_CMAKE_PATH "$ENV{SystemRoot}" _fuzzy_tipper_system_root)
    set(_fuzzy_tipper_system_runtime_excludes "^${_fuzzy_tipper_system_root}/")
elseif(APPLE)
    set(_fuzzy_tipper_system_runtime_excludes "^/System/Library/" "^/usr/lib/")
elseif(UNIX)
    set(_fuzzy_tipper_system_runtime_excludes "^/lib/" "^/lib64/" "^/usr/lib/" "^/usr/lib64/")
endif()
install(RUNTIME_DEPENDENCY_SET fuzzy_tipper_runtime_dependencies
    PRE_EXCLUDE_REGEXES "^api-ms-" "^ext-ms-"
    POST_EXCLUDE_REGEXES ${_fuzzy_tipper_system_runtime_excludes}
    RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}"
    LIBRARY DESTINATION "${CMAKE_INSTALL_BINDIR}"
)
install(FILES "${CMAKE_CURRENT_SOURCE_DIR}/resources/tipper.fll"
    DESTINATION "${CMAKE_INSTALL_DATADIR}/fuzzy_tipper"
)

if (FUZZY_TIPPER_BUILD_WITH_ICU)
    install(FILES "${RES_PACKAGE_FILE}"
        DESTINATION "${CMAKE_INSTALL_DATADIR}/fuzzy_tipper/i18n"
    )
endif()

if(APPLE)
    set_property(TARGET fuzzy_tipper PROPERTY INSTALL_RPATH "@loader_path")
elseif(UNIX)
    set_property(TARGET fuzzy_tipper PROPERTY INSTALL_RPATH "$ORIGIN")
endif()
