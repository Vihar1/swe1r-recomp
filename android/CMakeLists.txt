cmake_minimum_required(VERSION 3.18)
project(swe1r_android C)
# PORT_ROOT is set by build.sh
file(STRINGS ${PORT_ROOT}/android/sources.txt SOURCES)
list(TRANSFORM SOURCES PREPEND ${PORT_ROOT}/)

add_library(game OBJECT ${SOURCES}
    ${PORT_ROOT}/build/owned/globals_owned.c
    ${PORT_ROOT}/headless/crt.c ${PORT_ROOT}/headless/stubs.c
    ${PORT_ROOT}/headless/video.c ${PORT_ROOT}/headless/render.c ${PORT_ROOT}/headless/input.c ${PORT_ROOT}/headless/audio.c ${PORT_ROOT}/headless/fonts.c)
set_target_properties(game PROPERTIES POSITION_INDEPENDENT_CODE ON C_STANDARD 11 C_EXTENSIONS ON)
target_include_directories(game PRIVATE ${PORT_ROOT}/compat ${PORT_ROOT}/src ${PORT_ROOT}/src/generated
    ${PORT_ROOT}/standalone ${PORT_ROOT}/build/owned)
target_compile_definitions(game PRIVATE _GNU_SOURCE SWR_STANDALONE=1 SWR_DATA_RELOC=1 SWR_GLOBALS_OWNED=1)
target_compile_options(game PRIVATE -O2 -fsigned-char -fshort-wchar -fms-extensions -fno-strict-aliasing -fno-common -w
    -Wno-int-conversion -Wno-incompatible-pointer-types -Wno-incompatible-function-pointer-types -Wno-implicit-function-declaration)

add_library(main SHARED ${PORT_ROOT}/android/sdl_main.c ${PORT_ROOT}/android/gles.c $<TARGET_OBJECTS:game>)
target_include_directories(main PRIVATE ${PORT_ROOT}/headless)
target_link_libraries(main SDL2 GLESv2 m)
# keep the game's own symbols from being overridden by same-named system ones
target_link_options(main PRIVATE -Wl,-Bsymbolic)
