#pragma once

// Fadub scene @MODE@
struct SceneTile { int x, y, height, r, g, b; };
static constexpr SceneTile scene_tiles[] = {
// tiles begin
@TILES@
// tiles end
};

inline void tile_face(SDL_Renderer* renderer, SDL_FPoint a, SDL_FPoint b,
                      SDL_FPoint c, SDL_FPoint d, SDL_FColor color) {
    SDL_Vertex vertices[] = {{a,color,{}},{b,color,{}},{c,color,{}},{d,color,{}}};
    constexpr int indices[] = {0,1,2,0,2,3};
    SDL_RenderGeometry(renderer, nullptr, vertices, 4, indices, 6);
}

inline void draw_scene(SDL_Renderer* renderer, const fadub::Camera& camera) {
    for (const auto& t : scene_tiles) {
        if constexpr (@ISO@) {
            auto p = camera.world_to_screen((t.x-t.y)*30.f, (t.x+t.y)*15.f+24.f);
            float sy = p.y-t.height;
            SDL_FPoint left{p.x-30,sy}, front{p.x,sy+15}, right{p.x+30,sy};
            SDL_FPoint bottom{p.x,p.y+15};
            SDL_FColor top{t.r/255.f,t.g/255.f,t.b/255.f,1};
            tile_face(renderer,left,front,bottom,{left.x,p.y},{top.r*.65f,top.g*.65f,top.b*.65f,1});
            tile_face(renderer,front,right,{right.x,p.y},bottom,{top.r*.48f,top.g*.48f,top.b*.48f,1});
            tile_face(renderer,{p.x,sy-15},right,front,left,top);
        } else {
            auto p = camera.world_to_screen(t.x*36.f-18, t.y*36.f-18);
            SDL_FRect rect{p.x,p.y,35,35};
            SDL_SetRenderDrawColor(renderer,t.r,t.g,t.b,255);
            SDL_RenderFillRect(renderer,&rect);
        }
    }
}
