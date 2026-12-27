#include "test_runner.h"

#include "simulation.h"

using namespace fadub;

REGISTER_TEST(deterministic_tick_count_single_thread) {
    // Same number of ticks from same elapsed time -> deterministic.
    Simulation sim_a;
    Simulation sim_b;

    f64 dt = 1.0 / 60.0;
    for (int i = 0; i < 120; ++i) {  // 2 seconds of ticks
        sim_a.update(dt);
        sim_b.update(dt);
    }
    CHECK(sim_a.current_tick() == sim_b.current_tick());
    return true;
}
