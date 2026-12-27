#pragma once

#include <string>
#include <unordered_map>
#include <vector>
#include <memory>
#include <mutex>

#include "core_types.h"

namespace fadub {

// Opaque handle to any loaded asset.
struct AssetRef {
    u32 id = u32(-1);
    bool valid() const { return id != u32(-1); }
};

// Base handle type for typed asset access.
template <typename T>
struct TypedAsset {
    AssetRef ref;
    T* ptr = nullptr;
};

// Asset Manager: central resource cache. Textures, sprites, atlases, sounds,
// configs, recipes, maps. Resources are loaded once and shared via ref counting.
class AssetManager {
public:
    AssetManager();
    ~AssetManager();

    AssetManager(const AssetManager&) = delete;
    AssetManager& operator=(const AssetManager&) = delete;

    // Register/load an asset by name. Returns a stable handle.
    template <typename T>
    TypedAsset<T> load(std::string name, std::unique_ptr<T> data);

    // Look up an already-loaded asset by name.
    template <typename T>
    TypedAsset<T> get(std::string_view name);

    void release(AssetRef ref);

    [[nodiscard]] usize asset_count() const { return m_assets.size(); }

private:
    struct AssetEntryBase {
        virtual ~AssetEntryBase() = default;
        usize ref_count = 1;
    };

    template <typename T>
    struct AssetEntry : AssetEntryBase {
        std::unique_ptr<T> data;
    };

    std::unordered_map<std::string, AssetRef> m_name_to_ref;
    std::vector<std::unique_ptr<AssetEntryBase>> m_assets;
    mutable std::mutex m_mutex;
};

template <typename T>
TypedAsset<T> AssetManager::load(std::string name, std::unique_ptr<T> data) {
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_name_to_ref.find(name);
    if (it != m_name_to_ref.end()) {
        AssetRef ref = it->second;
        AssetEntry<T>* entry = static_cast<AssetEntry<T>*>(m_assets[(usize)ref.id].get());
        entry->ref_count += 1;
        return TypedAsset<T>{ref, entry->data.get()};
    }
    AssetRef ref{(u32)m_assets.size()};
    auto entry = std::make_unique<AssetEntry<T>>();
    entry->data = std::move(data);
    m_assets.push_back(std::move(entry));
    m_name_to_ref.emplace(std::move(name), ref);
    AssetEntry<T>* back_entry = static_cast<AssetEntry<T>*>(m_assets.back().get());
    return TypedAsset<T>{ref, back_entry->data.get()};
}

template <typename T>
TypedAsset<T> AssetManager::get(std::string_view name) {
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_name_to_ref.find(std::string(name));
    if (it == m_name_to_ref.end()) {
        return TypedAsset<T>{};
    }
    AssetRef ref = it->second;
    AssetEntry<T>* entry = static_cast<AssetEntry<T>*>(m_assets[(usize)ref.id].get());
    return TypedAsset<T>{ref, entry->data.get()};
}

} // namespace fadub
