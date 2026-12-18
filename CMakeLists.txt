cmake_minimum_required(VERSION 3.24)
project(sdl_graphs VERSION 0.1.0 LANGUAGES C)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

option(SDL_GRAPHS_USE_SYSTEM_SDL "Use installed SDL3 and SDL3_ttf CMake packages" OFF)
option(SDL_GRAPHS_BUILD_EXAMPLES "Build the SDL_graphs examples" ${PROJECT_IS_TOP_LEVEL})

if(SDL_GRAPHS_USE_SYSTEM_SDL)
    find_package(SDL3 3.4.0 CONFIG REQUIRED)
    find_package(SDL3_ttf 3.2.2 CONFIG REQUIRED)
    set(sdl_graphs_sdl SDL3::SDL3)
    set(sdl_graphs_ttf SDL3_ttf::SDL3_ttf)
else()
    include(cmake/SDLDependencies.cmake)
    sdl_graphs_fetch_sdl()
    set(sdl_graphs_sdl SDL3::SDL3-static)
    set(sdl_graphs_ttf SDL3_ttf::SDL3_ttf-static)
endif()

set(font_file "${CMAKE_CURRENT_SOURCE_DIR}/assets/PTC55F.ttf")
set(font_header "${CMAKE_CURRENT_BINARY_DIR}/sdl_graphs_font.h")
add_custom_command(
    OUTPUT "${font_header}"
    COMMAND "${CMAKE_COMMAND}" "-DFONT_FILE=${font_file}" "-DOUTPUT_FILE=${font_header}"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/EmbedFont.cmake"
    DEPENDS "${font_file}" "${CMAKE_CURRENT_SOURCE_DIR}/cmake/EmbedFont.cmake"
    VERBATIM
)

add_library(sdl_graphs_lib STATIC src/sdl_graphs.c src/sdl_toolbar.c "${font_header}")
add_library(sdl_graphs::sdl_graphs ALIAS sdl_graphs_lib)
set_target_properties(sdl_graphs_lib PROPERTIES EXPORT_NAME sdl_graphs)
target_compile_features(sdl_graphs_lib PUBLIC c_std_99)
target_include_directories(sdl_graphs_lib
    PUBLIC "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
           "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>"
    PRIVATE "${CMAKE_CURRENT_BINARY_DIR}"
)
target_link_libraries(sdl_graphs_lib PUBLIC ${sdl_graphs_ttf} ${sdl_graphs_sdl})
if(NOT MSVC)
    target_link_libraries(sdl_graphs_lib PRIVATE m)
endif()

function(add_graph_example name source)
    add_executable(${name} ${source})
    target_link_libraries(${name} PRIVATE sdl_graphs::sdl_graphs)

    if(WIN32 AND SDL_GRAPHS_USE_SYSTEM_SDL)
        foreach(dependency IN ITEMS ${sdl_graphs_sdl} ${sdl_graphs_ttf})
            get_target_property(dependency_type ${dependency} TYPE)
            if(dependency_type STREQUAL "SHARED_LIBRARY")
                add_custom_command(TARGET ${name} POST_BUILD
                    COMMAND "${CMAKE_COMMAND}" -E copy_if_different
                        "$<TARGET_FILE:${dependency}>" "$<TARGET_FILE_DIR:${name}>"
                    VERBATIM
                )
            endif()
        endforeach()
    endif()

    if(NOT SDL_GRAPHS_USE_SYSTEM_SDL)
        install(TARGETS ${name} RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}")
    endif()
endfunction()

if(SDL_GRAPHS_BUILD_EXAMPLES)
    add_graph_example(demo_multi_subplot examples/multi_subplot.c)
    add_graph_example(demo_main examples/main.c)
    add_graph_example(demo_scatter_plot examples/scatter_plot.c)
    add_graph_example(demo_simple examples/simple.c)
    add_graph_example(demo_grid examples/grid.c)
    add_graph_example(demo_live examples/live.c)
    add_graph_example(demo_equation_slider examples/equation_slider.c)
    add_graph_example(demo_toolbar examples/simple_toolbar.c)
    add_graph_example(demo_toolbar_multi examples/multi_toolbar.c)
    add_graph_example(demo_multi_subplot_w_toolbar examples/multi_subplot_w_toolbar.c)
    add_graph_example(demo_simple3d examples/simple3d.c)
endif()

set(sdl_graphs_docdir "${CMAKE_INSTALL_DATAROOTDIR}/doc/sdl_graphs")
install(FILES README.md DESTINATION "${sdl_graphs_docdir}")
install(FILES docs/LICENSE "docs/Paratype PT Sans Free Font License.txt"
    docs/BasicWindow.png docs/ToolBarSupport.png
    DESTINATION "${sdl_graphs_docdir}/docs"
)
install(FILES include/sdl_graphs.h include/sdl_toolbar.h
    DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}"
)
install(TARGETS sdl_graphs_lib EXPORT sdl_graphsTargets
    ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}"
)
set(sdl_graphs_cmakedir "${CMAKE_INSTALL_LIBDIR}/cmake/sdl_graphs")
install(EXPORT sdl_graphsTargets NAMESPACE sdl_graphs:: DESTINATION "${sdl_graphs_cmakedir}")
configure_package_config_file(cmake/sdl_graphsConfig.cmake.in sdl_graphsConfig.cmake
    INSTALL_DESTINATION "${sdl_graphs_cmakedir}"
)
write_basic_package_version_file(sdl_graphsConfigVersion.cmake COMPATIBILITY SameMinorVersion)
install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/sdl_graphsConfig.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/sdl_graphsConfigVersion.cmake"
    DESTINATION "${sdl_graphs_cmakedir}"
)

if(PROJECT_IS_TOP_LEVEL AND NOT SDL_GRAPHS_USE_SYSTEM_SDL)
    set(CPACK_GENERATOR "ZIP")
    set(CPACK_PACKAGE_NAME "SDL_graphs")
    if(CMAKE_GENERATOR_PLATFORM)
        set(package_arch "${CMAKE_GENERATOR_PLATFORM}")
    elseif(CMAKE_C_COMPILER_ARCHITECTURE_ID)
        set(package_arch "${CMAKE_C_COMPILER_ARCHITECTURE_ID}")
    elseif(CMAKE_C_COMPILER_TARGET)
        set(package_arch "${CMAKE_C_COMPILER_TARGET}")
    else()
        set(package_arch "${CMAKE_SYSTEM_PROCESSOR}")
    endif()
    set(CPACK_PACKAGE_FILE_NAME
        "SDL_graphs-${PROJECT_VERSION}-${CMAKE_SYSTEM_NAME}-${package_arch}-${CMAKE_C_COMPILER_ID}")
    include(CPack)
endif()
