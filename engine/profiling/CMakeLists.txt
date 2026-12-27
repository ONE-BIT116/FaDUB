# Profiler
add_library(fadub_profiling
    src/profiler.h
    src/profiler.cpp
)

target_include_directories(fadub_profiling PUBLIC
    $<INSTALL_INTERFACE:include/fadub/profiling>
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ../core/src
)

target_link_libraries(fadub_profiling PUBLIC
    fadub_core
)
