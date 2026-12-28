# Electrical network system
add_library(fadub_electricity
    src/electric_network.h
    src/electric_network.cpp
)

target_include_directories(fadub_electricity PUBLIC
    $<INSTALL_INTERFACE:include/fadub/electricity>
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ../core/src
)

target_link_libraries(fadub_electricity PUBLIC
    fadub_core
)
