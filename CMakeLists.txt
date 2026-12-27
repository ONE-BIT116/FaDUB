cmake_minimum_required(VERSION 3.25)
project(FaDUB
    VERSION 0.1.0
    LANGUAGES CXX
)

set(FADUB_VERSION_MAJOR 0)
set(FADUB_VERSION_MINOR 1)
set(FADUB_VERSION_PATCH 0)

# C++20, MSVC-friendly warnings, no Microsoft extensions
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")

if(MSVC)
    add_compile_options(/W4 /WX- /permissive- /utf-8)
    add_link_options(/NODEFAULTLIB:libcmt)
elseif(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    add_compile_options(-Wall -Wextra -Wpedantic -Wno-unused-parameter)
endif()

# Output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# SDL3 requirement
find_package(SDL3 REQUIRED)

# Modules
add_subdirectory(engine/core)
add_subdirectory(engine/platform)
add_subdirectory(engine/graphics)
add_subdirectory(engine/world)
add_subdirectory(engine/entities)
add_subdirectory(engine/simulation)
add_subdirectory(engine/transport)
add_subdirectory(engine/fluids)
add_subdirectory(engine/electricity)
add_subdirectory(engine/inventory)
add_subdirectory(engine/physics)
add_subdirectory(engine/assets)
add_subdirectory(engine/audio)
add_subdirectory(engine/jobs)
add_subdirectory(engine/serialization)
add_subdirectory(engine/profiling)

# Executable
add_executable(FaDUB
    src/main.cpp
)

target_link_libraries(FaDUB PRIVATE
    fadub_core
    fadub_platform
    fadub_graphics
    fadub_world
    fadub_entities
    fadub_physics
    fadub_assets
    fadub_simulation
    fadub_transport
    fadub_electricity
    fadub_inventory
    fadub_fluids
    fadub_profiling
)

target_compile_definitions(FaDUB PRIVATE
    FADUB_VERSION_MAJOR=${FADUB_VERSION_MAJOR}
    FADUB_VERSION_MINOR=${FADUB_VERSION_MINOR}
    FADUB_VERSION_PATCH=${FADUB_VERSION_PATCH}
)

add_subdirectory(editor)
add_subdirectory(games/factory_demo)
add_subdirectory(tests)
add_subdirectory(benchmarks)
