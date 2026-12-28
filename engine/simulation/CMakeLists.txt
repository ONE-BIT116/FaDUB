# Simulation system (fixed timestep, sleep/wake, systems)
add_library(fadub_simulation
    src/timestep.h
    src/timestep.cpp
    src/simulation.h
    src/simulation.cpp
)

target_include_directories(fadub_simulation PUBLIC
    $<INSTALL_INTERFACE:include/fadub/simulation>
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ../core/src
)

target_link_libraries(fadub_simulation PUBLIC
    fadub_core
    fadub_inventory
)
