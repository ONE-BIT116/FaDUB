# Inventory system + recipes
add_library(fadub_inventory
    src/inventory.h
    src/recipe.h
)

target_include_directories(fadub_inventory PUBLIC
    $<INSTALL_INTERFACE:include/fadub/inventory>
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ../core/src
)

target_link_libraries(fadub_inventory PUBLIC
    fadub_core
)
