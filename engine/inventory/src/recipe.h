#pragma once

#include <vector>
#include <string>
#include <cstdint>

#include "core_types.h"

namespace fadub {

// One ingredient or product entry.
struct RecipeItem {
    u32 item_id = 0;
    u32 amount = 0;
};

// A production recipe: inputs -> outputs (+ byproducts), with crafting time.
struct Recipe {
    u32 id = 0;
    std::string name;
    f32 craft_time_seconds = 1.0;   // base time at speed 1.0
    f32 energy_per_craft = 0.0;     // energy consumed per craft
    std::vector<RecipeItem> inputs;
    std::vector<RecipeItem> outputs;
    std::vector<RecipeItem> byproducts;  // optional secondary outputs
};

} // namespace fadub
