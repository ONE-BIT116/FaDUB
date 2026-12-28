# Entity system
add_library(fadub_entities
    src/entity_manager.h
    src/entity_manager.cpp
)

target_include_directories(fadub_entities PUBLIC
    $<INSTALL_INTERFACE:include/fadub/entities>
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ../core/src
)

target_link_libraries(fadub_entities PUBLIC
    fadub_core
)
