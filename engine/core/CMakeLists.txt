# Engine Core
add_library(fadub_core
    src/core_types.h
    src/core_types.cpp
    src/math.h
    src/math.cpp
    src/log.h
    src/log.cpp
)

target_include_directories(fadub_core PUBLIC
    $<INSTALL_INTERFACE:include/fadub/core>
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# Core is dependency-free.
