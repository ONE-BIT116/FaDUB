# Physics / collision system
add_library(fadub_physics
    src/collision.h
    src/collision.cpp
)

target_include_directories(fadub_physics PUBLIC
    $<INSTALL_INTERFACE:include/fadub/physics>
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ../core/src
)

target_link_libraries(fadub_physics PUBLIC
    fadub_core
)
