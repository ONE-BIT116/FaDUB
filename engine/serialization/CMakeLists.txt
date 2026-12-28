# Save/load system (stub - to be implemented in stage 5)
add_library(fadub_serialization INTERFACE)
target_include_directories(fadub_serialization INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)
