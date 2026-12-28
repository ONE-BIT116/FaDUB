# World system: tiles, chunks, spatial index
add_library(fadub_world
    src/world.h
    src/world.cpp
    src/chunk.h
    src/chunk.cpp
    src/tile.h
    src/tile.cpp
)

target_include_directories(fadub_world PUBLIC
    $<INSTALL_INTERFACE:include/fadub/world>
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(fadub_world PUBLIC
    fadub_core
)
