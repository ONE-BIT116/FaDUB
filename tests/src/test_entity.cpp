#include "test_runner.h"

#include "entity_manager.h"

using namespace fadub;

REGISTER_TEST(entity_create_and_destroy) {
    EntityManager mgr;
    EntityId a = mgr.create_entity();
    EntityId b = mgr.create_entity();
    CHECK(!a.is_null());
    CHECK(!b.is_null());
    CHECK(a != b);
    CHECK(mgr.is_alive(a));
    CHECK(mgr.is_alive(b));

    mgr.destroy_entity(a);
    CHECK(!mgr.is_alive(a));
    CHECK(mgr.is_alive(b));

    // Recycled id gets a new generation -> stale reference detected.
    EntityId c = mgr.create_entity();
    CHECK(c.index == a.index);
    CHECK(c.generation == a.generation + 1);
    CHECK(mgr.is_alive(c));
    CHECK(!mgr.is_alive(a));  // old id is stale
    return true;
}

REGISTER_TEST(entity_pool_recycling_no_leak) {
    EntityManager mgr;
    const int N = 1000;
    std::vector<EntityId> ids;
    ids.reserve(N);
    for (int i = 0; i < N; ++i) ids.push_back(mgr.create_entity());
    CHECK(mgr.entity_count() == N);
    for (auto& id : ids) mgr.destroy_entity(id);
    CHECK(mgr.entity_count() == 0);
    // Re-create: LIFO free list recycles the most recently destroyed index.
    EntityId again = mgr.create_entity();
    CHECK(again.index == ids.back().index);
    CHECK(again.generation == ids.back().generation + 1);
    return true;
}
