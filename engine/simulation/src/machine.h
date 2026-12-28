#pragma once

#include <cstdint>
#include <string>

#include "core_types.h"
#include "inventory.h"

namespace fadub {

// Production machine state. Stored per-machine entity in a SoA component
// storage (data-oriented). Updated by the machine simulation system each tick
// only when the machine is active, powered, and has work to do.
struct Machine {
    u32 entity_index = 0;   // back-reference to owning entity index

    RecipeHandle recipe = RecipeHandle{};   // current recipe (null = idle)
    f32 progress = 0.0f;          // accumulated craft progress [0, craft_time]
    f32 craft_time = 1.0f;        // seconds needed per craft (from recipe + speed)
    f32 energy_per_craft = 0.0f;  // energy consumed per completed craft

    u32 input_inventory_index = u32(-1);   // slot in world inventory array
    u32 output_inventory_index = u32(-1);

    bool powered = false;   // has electric power
    bool enabled = true;    // player toggle

    // Sleep/wake hints.
    bool waiting_for_inputs = false;
    bool output_full = false;
};

} // namespace fadub
