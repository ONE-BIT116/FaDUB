#include <SDL3/SDL.h>
#include "camera.h"
#include "platform.h"
#include "window.h"
#include "scene.h"

int run_game() {
    fadub::Window window;
    fadub::WindowConfig config;
    config.title = "@TITLE@";
    if (!window.create(config)) return 1;

    SDL_Renderer* renderer = SDL_CreateRenderer(window.native_handle(), nullptr);
    if (!renderer) return 1;
    SDL_SetRenderVSync(renderer, 1);
    fadub::Camera camera;
    while (window.poll_events()) {
        int width, height;
        SDL_GetRenderOutputSize(renderer, &width, &height);
        camera.set_viewport(width, height);
        SDL_SetRenderDrawColor(renderer, 23, 28, 38, 255);
        SDL_RenderClear(renderer);
        draw_scene(renderer, camera);
        SDL_RenderPresent(renderer);
        SDL_Delay(1);
    }
    SDL_DestroyRenderer(renderer);
    return 0;
}

int main() {
    if (!fadub::platform_init()) return 1;
    int result = run_game();
    fadub::platform_shutdown();
    return result;
}
