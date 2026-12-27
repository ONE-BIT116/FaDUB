# Asset manager
add_library(fadub_assets
    src/asset_manager.h
    src/asset_manager.cpp
)

target_include_directories(fadub_assets PUBLIC
    $<INSTALL_INTERFACE:include/fadub/assets>
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ../core/src
)

target_link_libraries(fadub_assets PUBLIC
    fadub_core
)
