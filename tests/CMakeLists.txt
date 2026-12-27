# Automated tests
add_executable(FaDUBTests
    src/test_runner.cpp
    src/test_main.cpp
    src/test_math.cpp
    src/test_entity.cpp
    src/test_inventory.cpp
    src/test_machine.cpp
    src/test_transport.cpp
    src/test_fluids.cpp
    src/test_sleep_wake.cpp
    src/test_determinism.cpp
)

target_link_libraries(FaDUBTests PRIVATE
    fadub_core
    fadub_entities
    fadub_simulation
    fadub_inventory
    fadub_transport
    fadub_fluids
    fadub_physics
    fadub_assets
    fadub_world
)

target_include_directories(FaDUBTests PRIVATE
    ${CMAKE_SOURCE_DIR}/tests/src
    ${CMAKE_SOURCE_DIR}/engine/core/src
    ${CMAKE_SOURCE_DIR}/engine/entities/src
    ${CMAKE_SOURCE_DIR}/engine/simulation/src
    ${CMAKE_SOURCE_DIR}/engine/inventory/src
    ${CMAKE_SOURCE_DIR}/engine/transport/src
    ${CMAKE_SOURCE_DIR}/engine/fluids/src
    ${CMAKE_SOURCE_DIR}/engine/physics/src
    ${CMAKE_SOURCE_DIR}/engine/assets/src
    ${CMAKE_SOURCE_DIR}/engine/world/src
)
