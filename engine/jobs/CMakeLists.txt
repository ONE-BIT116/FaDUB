# Job system (stub - to be implemented in stage 6)
add_library(fadub_jobs INTERFACE)
target_include_directories(fadub_jobs INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)
