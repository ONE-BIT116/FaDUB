#pragma once

#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

#include "core_types.h"

namespace fadub {

struct AtlasEntry {
    std::string name;
    u32 texture_id = 0;
    f32 u0 = 0.0f, v0 = 0.0f, u1 = 0.0f, v1 = 0.0f;
    i32 width = 0;
    i32 height = 0;
};

// Simple texture atlas: maps named textures to UV regions.
class TextureAtlas {
public:
    TextureAtlas() = default;
    ~TextureAtlas() = default;

    void add(u32 texture_id, std::string name,
             f32 u0, f32 v0, f32 u1, f32 v1,
             i32 width, i32 height);

    [[nodiscard]] const AtlasEntry* find(std::string_view name) const;

private:
    std::unordered_map<std::string, AtlasEntry> m_entries;
};

} // namespace fadub
