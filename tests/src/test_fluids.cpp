#include "test_runner.h"

#include "fluid_segment.h"

using namespace fadub;

REGISTER_TEST(fluid_segment_add_remove_conservation) {
    FluidSegment seg(1);
    seg.set_capacity(100.0f);
    seg.set_fluid(7);  // water

    f32 added = seg.add_fluid(40.0f);
    CHECK(added == 40.0f);
    CHECK(seg.volume() == 40.0f);
    CHECK(seg.free_space() == 60.0f);

    f32 removed = seg.remove_fluid(15.0f);
    CHECK(removed == 15.0f);
    CHECK(seg.volume() == 25.0f);

    // Remove more than present -> only what's available.
    removed = seg.remove_fluid(1000.0f);
    CHECK(removed == 25.0f);
    CHECK(seg.volume() == 0.0f);
    CHECK(seg.is_empty());
    return true;
}

REGISTER_TEST(fluid_segment_merge_conservation) {
    FluidSegment a(1);
    a.set_capacity(100.0f);
    a.set_fluid(7);
    a.add_fluid(60.0f);

    FluidSegment b(2);
    b.set_capacity(80.0f);
    b.set_fluid(7);
    b.add_fluid(20.0f);

    f32 total_before = a.volume() + b.volume();
    CHECK(a.merge_into(b));  // compatible fluids merge
    f32 total_after = a.volume() + b.volume();
    CHECK(total_after == total_before);  // fluid conserved
    return true;
}

REGISTER_TEST(fluid_segment_no_mixing) {
    FluidSegment a(1);
    a.set_capacity(100.0f);
    a.set_fluid(7);  // water
    a.add_fluid(30.0f);

    FluidSegment b(2);
    b.set_capacity(100.0f);
    b.set_fluid(11);  // oil
    b.add_fluid(30.0f);

    CHECK(!a.merge_into(b));  // incompatible fluids must not mix
    CHECK(a.volume() == 30.0f);
    CHECK(b.volume() == 30.0f);
    return true;
}
