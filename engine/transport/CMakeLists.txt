# Transport system (transport lines, belts, items)
add_library(fadub_transport
    src/transport.h
    src/transport.cpp
)

target_include_directories(fadub_transport PUBLIC
    $<INSTALL_INTERFACE:include/fadub/transport>
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ../core/src
)

target_link_libraries(fadub_transport PUBLIC
    fadub_core
)
