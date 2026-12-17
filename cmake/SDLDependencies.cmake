include(FetchContent)

function(sdl_graphs_fetch_sdl)
    set(SDL_SHARED OFF)
    set(SDL_STATIC ON)
    set(SDL_INSTALL ON)
    set(SDL_INSTALL_CPACK OFF)
    set(SDL_RELOCATABLE ON)
    set(SDL_TEST_LIBRARY OFF)
    set(SDL_TESTS OFF)
    set(BUILD_SHARED_LIBS OFF)
    set(SDLTTF_INSTALL ON)
    set(SDLTTF_RELOCATABLE ON)
    set(SDLTTF_VENDORED ON)
    set(SDLTTF_HARFBUZZ OFF)
    set(SDLTTF_PLUTOSVG OFF)
    set(SDLTTF_SAMPLES OFF)

    FetchContent_Declare(SDL3
        URL https://www.libsdl.org/release/SDL3-3.4.12.tar.gz
        URL_HASH SHA256=f07b958a9ac5020fb7a44cadb957f658b2149c3c8abb4f63145fac9303249db7
    )
    # The 3.2.2 source archive omits FreeType. The tag pins its Git submodule.
    FetchContent_Declare(SDL3_ttf
        GIT_REPOSITORY https://github.com/libsdl-org/SDL_ttf.git
        GIT_TAG release-3.2.2
        GIT_SHALLOW TRUE
        GIT_SUBMODULES external/freetype
        GIT_SUBMODULES_RECURSE FALSE
    )
    FetchContent_MakeAvailable(SDL3 SDL3_ttf)
    FetchContent_GetProperties(SDL3_ttf SOURCE_DIR sdl_ttf_source_dir)
    install(FILES "${sdl_ttf_source_dir}/external/freetype/docs/FTL.TXT"
        DESTINATION "${CMAKE_INSTALL_DATAROOTDIR}/licenses/FreeType"
    )
endfunction()
