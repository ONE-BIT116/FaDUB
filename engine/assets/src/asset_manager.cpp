#include "asset_manager.h"

namespace fadub {

AssetManager::AssetManager() = default;

AssetManager::~AssetManager() = default;

void AssetManager::release(AssetRef ref) {
    std::lock_guard<std::mutex> lock(m_mutex);
    if (!ref.valid() || ref.id >= (u32)m_assets.size()) return;
    AssetEntryBase* entry = m_assets[(usize)ref.id].get();
    if (entry->ref_count > 1) {
        entry->ref_count -= 1;
        return;
    }
    entry->ref_count = 0;
    // Leave the slot in place (handle stays valid); data freed via unique_ptr.
}

} // namespace fadub
