#pragma once

#include <vector>
#include <unordered_map>
#include <cstdint>
#include <algorithm>

#include "core_types.h"

namespace fadub {

// A stack of one item type.
struct ItemStack {
    u32 item_id = 0;   // 0 = empty slot
    u32 count = 0;
    u32 max_stack = 100;

    [[nodiscard]] bool empty() const { return item_id == 0 || count == 0; }
    [[nodiscard]] bool full() const { return count >= max_stack; }
    [[nodiscard]] u32 space() const { return full() ? 0 : max_stack - count; }
};

// An inventory: fixed slots of item stacks.
class Inventory {
public:
    explicit Inventory(usize slot_count, u32 default_max_stack = 100)
        : m_slots(slot_count), m_default_max_stack(default_max_stack) {
        for (auto& s : m_slots) s.max_stack = default_max_stack;
    }

    [[nodiscard]] usize slot_count() const { return m_slots.size(); }
    [[nodiscard]] ItemStack const& slot(usize i) const { return m_slots[i]; }
    [[nodiscard]] ItemStack& slot(usize i) { return m_slots[i]; }

    // Total count of item_id across all slots.
    [[nodiscard]] u32 item_count(u32 item_id) const {
        u32 total = 0;
        for (auto const& s : m_slots) {
            if (s.item_id == item_id) total += s.count;
        }
        return total;
    }

    // Free space for item_id (stackable into existing partial stacks + empty slots).
    [[nodiscard]] u32 free_space(u32 item_id) const {
        u32 free = 0;
        for (auto const& s : m_slots) {
            if (s.empty()) {
                free += m_default_max_stack;
            } else if (s.item_id == item_id) {
                free += s.space();
            }
        }
        return free;
    }

    // Insert up to `amount` of item_id. Returns amount actually inserted.
    u32 insert(u32 item_id, u32 amount);

    // Remove up to `amount` of item_id. Returns amount actually removed.
    u32 remove(u32 item_id, u32 amount);

    // Can we fit `amount` of item_id?
    [[nodiscard]] bool can_insert(u32 item_id, u32 amount) const {
        return free_space(item_id) >= amount;
    }

    // Do we have at least `amount` of item_id?
    [[nodiscard]] bool has(u32 item_id, u32 amount) const {
        return item_count(item_id) >= amount;
    }

    void clear() {
        for (auto& s : m_slots) s = ItemStack{};
    }

private:
    std::vector<ItemStack> m_slots;
    u32 m_default_max_stack;
};

inline u32 Inventory::insert(u32 item_id, u32 amount) {
    u32 remaining = amount;
    // Fill existing partial stacks first.
    for (auto& s : m_slots) {
        if (remaining == 0) break;
        if (s.item_id == item_id && !s.full()) {
            u32 add = std::min(remaining, s.space());
            s.count += add;
            remaining -= add;
        }
    }
    // Then empty slots.
    for (auto& s : m_slots) {
        if (remaining == 0) break;
        if (s.empty()) {
            u32 add = std::min(remaining, m_default_max_stack);
            s.item_id = item_id;
            s.count = add;
            remaining -= add;
        }
    }
    return amount - remaining;
}

inline u32 Inventory::remove(u32 item_id, u32 amount) {
    u32 remaining = amount;
    for (auto& s : m_slots) {
        if (remaining == 0) break;
        if (s.item_id == item_id && s.count > 0) {
            u32 take = std::min(remaining, s.count);
            s.count -= take;
            remaining -= take;
            if (s.count == 0) s.item_id = 0;
        }
    }
    return amount - remaining;
}

} // namespace fadub
