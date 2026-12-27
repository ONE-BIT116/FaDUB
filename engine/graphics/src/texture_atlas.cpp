#include "texture_atlas.h"

namespace fadub {

void TextureAtlas::add(u32 texture_id, std::string name,
                       f32 u0, f32 v0, f32 u1, f32 v1,
                       i32 width, i32 height) {
    AtlasEntry entry;
    entry.texture_id = texture_id;
    entry.name = std::move(name);
    entry.u0 = u0; entry.v0 = v0;
    entry.u1 = u1; entry.v1 = v1;
    entry.width = width;
    entry.height = height;
    m_entries.emplace(entry.name, entry);
}

const AtlasEntry* TextureAtlas::find(std::string_view name) const {
    auto it = m_entries.find(std::string(name));
    if (it == m_entries.end()) {
        return nullptr;
    }
    return &it->second;
}

} // namespace fadub
