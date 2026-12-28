# Audio system (stub - to be implemented in stage 5)
add_library(fadub_audio INTERFACE)
target_include_directories(fadub_audio INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)
