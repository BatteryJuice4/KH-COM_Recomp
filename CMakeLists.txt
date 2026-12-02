cmake_minimum_required(VERSION 3.20)
project(KingdomHeartsChainOfMemoriesRecomp C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Pull gbarecomp in as a real CMake subproject (not the standalone
# runtime.cmake script) so gbarecomp_runtime/_debug/_gba/_armv4t resolve to
# actual targets (include dirs, SDL2 propagation, etc.) instead of bare -l
# flags with no search path.
#
# Default: the `gbarecomp` git submodule. Falls back to a sibling
# ../gbarecomp-main checkout if the submodule hasn't been initialized.
# Override with -DGBARECOMP_ROOT=<path>.
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/gbarecomp/CMakeLists.txt")
    set(_khcom_default_gbarecomp "${CMAKE_CURRENT_SOURCE_DIR}/gbarecomp")
else()
    set(_khcom_default_gbarecomp "${CMAKE_CURRENT_SOURCE_DIR}/../gbarecomp-main")
endif()
set(GBARECOMP_ROOT "${_khcom_default_gbarecomp}"
    CACHE PATH "Path to gbarecomp core")
add_subdirectory("${GBARECOMP_ROOT}" gbarecomp-core)

file(GLOB KHCOM_GENERATED_SHARDS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/generated/recompiled_[0-9][0-9][0-9].cpp")
# The shards are ~13 MB each; -O3 on them needs far more compiler memory
# than -O2 for little runtime gain. Same setting mstan's game repos use.
if(NOT MSVC)
    set_source_files_properties(${KHCOM_GENERATED_SHARDS} PROPERTIES
        COMPILE_OPTIONS "-O2;-g0")
endif()

add_executable(KingdomHeartsChainOfMemoriesRecomp
    src/main.cpp
    ${KHCOM_GENERATED_SHARDS}
    generated/dispatch_table.cpp
)
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/generated/symbol_map.cpp")
    target_sources(KingdomHeartsChainOfMemoriesRecomp PRIVATE generated/symbol_map.cpp)
endif()

target_include_directories(KingdomHeartsChainOfMemoriesRecomp PRIVATE
    "${GBARECOMP_ROOT}/src/armv4t"
    "${GBARECOMP_ROOT}/src/gba"
    "${GBARECOMP_ROOT}/src/runtime"
    "${GBARECOMP_ROOT}/src/debug"
)

# The four gbarecomp archives are mutually recursive; GNU ld needs an
# explicit --start-group/--end-group (see gbarecomp's own
# target_link_gbarecomp_runtime_stack for the same fix). Apple's ld64 and
# MSVC resolve archive cycles without help.
if(APPLE OR MSVC)
    target_link_libraries(KingdomHeartsChainOfMemoriesRecomp PRIVATE
        gbarecomp_armv4t gbarecomp_gba gbarecomp_runtime gbarecomp_debug)
else()
    target_link_libraries(KingdomHeartsChainOfMemoriesRecomp PRIVATE
        -Wl,--start-group
        gbarecomp_armv4t gbarecomp_gba gbarecomp_runtime gbarecomp_debug
        -Wl,--end-group)
endif()

target_compile_definitions(KingdomHeartsChainOfMemoriesRecomp PRIVATE
    GBARECOMP_DEFAULT_DEBUG_PORT=19842
    GBARECOMP_WINDOW_TITLE="Kingdom Hearts: Chain of Memories"
    GBARECOMP_DEFAULT_GAME_CONFIG="game.toml"
)
