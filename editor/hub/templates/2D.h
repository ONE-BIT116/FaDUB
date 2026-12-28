#pragma once

// Top-down tile map with a river and a wooden bridge.
inline void draw_scene(SDL_Renderer* renderer, const fadub::Camera& camera) {
    for (int y = -5; y <= 5; ++y) {
        for (int x = -8; x <= 8; ++x) {
            auto pos = camera.world_to_screen(x * 36.f - 18.f, y * 36.f - 18.f);
            SDL_FRect tile{pos.x, pos.y, 35.f, 35.f};
            if (x == 0 && y == 0) SDL_SetRenderDrawColor(renderer, 210, 154, 88, 255);
            else if (x == 0) SDL_SetRenderDrawColor(renderer, 62, 153, 191, 255);
            else SDL_SetRenderDrawColor(renderer, 67, 140 + 8 * ((x+y+20)%2), 107, 255);
            SDL_RenderFillRect(renderer, &tile);
        }
    }
}
