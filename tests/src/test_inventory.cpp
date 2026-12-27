#include "test_runner.h"

#include "inventory.h"

using namespace fadub;

REGISTER_TEST(inventory_insert_remove_conservation) {
    Inventory inv(10);
    // Insert 250 iron into a 10-slot inventory with stack max 100 -> 2 full + 1 partial.
    u32 inserted = inv.insert(1, 250);
    CHECK(inserted == 250);
    CHECK(inv.item_count(1) == 250);

    // Can't insert more than free space.
    u32 extra = inv.insert(1, 1000);
    CHECK(extra == 750);  // free space remaining (1000 cap - 250 used)
    CHECK(inv.item_count(1) == 1000);
    CHECK(inv.free_space(1) == 0);

    // Remove exactly.
    u32 removed = inv.remove(1, 150);
    out_msg = "removed=" + std::to_string(removed) + " count=" +
              std::to_string(inv.item_count(1)) + " extra=" +
              std::to_string(extra);
    CHECK(removed == 150);
    CHECK(inv.item_count(1) == 850);

    // Remove more than present -> only what's there (850 remain).
    removed = inv.remove(1, 1000);
    CHECK(removed == 850);
    CHECK(inv.item_count(1) == 0);
    return true;
}

REGISTER_TEST(inventory_no_duplication) {
    Inventory inv(5);
    inv.insert(7, 100);
    u32 before = inv.item_count(7);
    u32 removed = inv.remove(7, 30);
    CHECK(removed == 30);
    CHECK(inv.item_count(7) == before - 30);
    // Total resource conserved across insert+remove.
    return true;
}
