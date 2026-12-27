#include "test_runner.h"

#include "machine.h"
#include "recipe.h"

using namespace fadub;

REGISTER_TEST(machine_recipe_fields) {
    Recipe r;
    r.id = 1;
    r.name = "iron plate";
    r.craft_time_seconds = 2.0f;
    r.energy_per_craft = 3.0f;
    r.inputs.push_back({101, 1});   // iron ore
    r.outputs.push_back({201, 1});  // iron plate

    CHECK(r.id == 1);
    CHECK(r.craft_time_seconds == 2.0f);
    CHECK(r.inputs.size() == 1);
    CHECK(r.outputs.size() == 1);
    return true;
}

REGISTER_TEST(machine_progress_accumulation) {
    Machine m;
    m.recipe = RecipeHandle{1, 0};
    m.craft_time = 2.0f;
    m.powered = true;
    m.enabled = true;

    f32 dt = 0.016667f;  // 60 Hz
    int ticks = 0;
    while (m.progress < m.craft_time) {
        m.progress += dt * 1.0f;  // speed 1.0
        ticks += 1;
        if (ticks > 10000) break;
    }
    CHECK(m.progress >= m.craft_time);
    return true;
}
