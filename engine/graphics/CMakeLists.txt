# Graphics renderer (SDL GPU, hardware-accelerated 2.5D)
add_library(fadub_graphics
    src/renderer.h
    src/renderer.cpp
    src/gpu_device.h
    src/gpu_device.cpp
    src/sprite_batch.h
    src/sprite_batch.cpp
    src/texture_atlas.h
    src/texture_atlas.cpp
    src/camera.h
    src/camera.cpp
    src/isometric_map.h
    src/isometric_map.cpp
)

target_include_directories(fadub_graphics PUBLIC
    $<INSTALL_INTERFACE:include/fadub/graphics>
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/../platform/src
    ${CMAKE_CURRENT_SOURCE_DIR}/../core/src
)

target_link_libraries(fadub_graphics PUBLIC
    fadub_core
    fadub_platform
    SDL3::SDL3
)
