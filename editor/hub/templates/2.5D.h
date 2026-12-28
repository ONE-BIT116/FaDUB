#pragma once

inline void face(SDL_Renderer* renderer, SDL_FPoint a, SDL_FPoint b, SDL_FPoint c,
                 SDL_FPoint d, SDL_FColor color) {
    SDL_Vertex vertices[] = {{a,color,{}}, {b,color,{}}, {c,color,{}}, {d,color,{}}};
    const int indices[] = {0,1,2, 0,2,3};
    SDL_RenderGeometry(renderer, nullptr, vertices, 4, indices, 6);
}

// Draw the island from back to front so higher terraces cover distant tiles.
inline void draw_scene(SDL_Renderer* renderer, const fadub::Camera& camera) {
    for (int y = -4; y <= 4; ++y) {
        for (int x = -4; x <= 4; ++x) {
            auto base = camera.world_to_screen((x-y)*30.f, (x+y)*15.f + 24.f);
            float h = x*x+y*y <= 4 ? 48.f : (x*x+y*y <= 12 ? 32.f : 16.f);
            float sx = base.x, sy = base.y - h;
            SDL_FPoint left{sx-30,sy}, right{sx+30,sy}, front{sx,sy+15};
            SDL_FPoint bottom{sx,front.y+h};
            face(renderer, left, front, bottom, {left.x,sy+h}, {.20f,.38f,.35f,1});
            face(renderer, front, right, {right.x,sy+h}, bottom, {.15f,.29f,.30f,1});
            face(renderer, {sx,sy-15}, right, front, left, {.36f,h/240.f+.44f,.45f,1});
        }
    }
}
