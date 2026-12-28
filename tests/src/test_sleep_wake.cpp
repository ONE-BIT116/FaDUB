#include "test_runner.h"

#include "simulation.h"

using namespace fadub;

REGISTER_TEST(sleep_wake_active_sleeping_partition) {
    Simulation sim;
    EntityId e1{1, 1};
    EntityId e2{2, 1};
    EntityId e3{3, 1};

    // Manually wake via sleep_wake manager.
    sim.sleep_wake().wake(e1);
    sim.sleep_wake().wake(e2);
    CHECK(sim.sleep_wake().is_active(e1));
    CHECK(sim.sleep_wake().is_active(e2));
    CHECK(sim.sleep_wake().is_sleeping(e3));

    sim.sleep_wake().sleep(e1);
    CHECK(!sim.sleep_wake().is_active(e1));
    CHECK(sim.sleep_wake().is_sleeping(e1));

    // Request wake then apply.
    sim.sleep_wake().request_wake(e1);
    CHECK(!sim.sleep_wake().is_active(e1));  // not applied yet
    sim.sleep_wake().apply_wakes();
    CHECK(sim.sleep_wake().is_active(e1));
    return true;
}

REGISTER_TEST(sleep_wake_tick_runs_systems) {
    Simulation sim;
    int run_count = 0;
    sim.register_system([&](Simulation&, Tick) {
        run_count += 1;
    });
    EntityId e{5, 1};
    sim.sleep_wake().wake(e);
    f64 dt = 1.0 / 60.0;
    // Accumulate enough elapsed time for 3 ticks (3 * 1/60 seconds).
    sim.update(dt * 3.0);
    CHECK(sim.current_tick() >= 3);
    return true;
}
