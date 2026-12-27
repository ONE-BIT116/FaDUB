# Fluid system (fluid segments per Factorio FFF #416)
add_library(fadub_fluids
    src/fluid_segment.h
    src/fluid_segment.cpp
)

target_include_directories(fadub_fluids PUBLIC
    $<INSTALL_INTERFACE:include/fadub/fluids>
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ../core/src
)

target_link_libraries(fadub_fluids PUBLIC
    fadub_core
)
