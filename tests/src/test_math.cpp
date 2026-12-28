#include "test_runner.h"

#include "math.h"

using namespace fadub;
using namespace fadub::math;

REGISTER_TEST(isometric_round_trip) {
    // tile_to_screen then screen_to_tile should recover the tile.
    for (int tx = -10; tx <= 10; ++tx) {
        for (int ty = -10; ty <= 10; ++ty) {
            FVec2 s = tile_to_screen(tx, ty, 0.0f);
            TileCoord back = screen_to_tile(s.x, s.y);
            if (back.x != tx || back.y != ty) {
                out_msg = "round-trip failed";
                return false;
            }
        }
    }
    return true;
}

REGISTER_TEST(isometric_height_shift) {
    FVec2 base = tile_to_screen(0, 0, 0.0f);
    FVec2 high = tile_to_screen(0, 0, 16.0f);
    // Height should shift screen y upward.
    if (high.y >= base.y) {
        out_msg = "height did not shift screen position up";
        return false;
    }
    return true;
}
