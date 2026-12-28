# Platform layer (window + event loop via SDL3)
add_library(fadub_platform
    src/platform.h
    src/platform.cpp
    src/window.h
    src/window.cpp
)

target_include_directories(fadub_platform PUBLIC
    $<INSTALL_INTERFACE:include/fadub/platform>
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ../core/src
)

target_link_libraries(fadub_platform PUBLIC
    SDL3::SDL3
)
