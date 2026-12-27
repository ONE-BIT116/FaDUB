#include <SDL3/SDL.h>

#include "../engine/core/src/log.h"
#include "../engine/platform/src/platform.h"
#include "../engine/platform/src/window.h"
#include "../engine/graphics/src/renderer.h"
#include "../engine/graphics/src/camera.h"
#include "../engine/graphics/src/isometric_map.h"
#include "../engine/graphics/src/sprite_batch.h"
#include "../engine/world/src/world.h"
#include "../engine/profiling/src/profiler.h"

using namespace fadub;

int main(int /*argc*/, char** /*argv*/) {
    log(LogLevel::Info, "fadub", "FaDUB Engine starting");

    if (!platform_init()) {
        log(LogLevel::Error, "fadub", "platform init failed");
        return 1;
    }

    WindowConfig cfg;
    cfg.title = "FaDUB Engine - Stage 1: Isometric Map + Camera";
    cfg.width = 1280;
    cfg.height = 720;

    Window window;
    if (!window.create(cfg)) {
        log(LogLevel::Error, "fadub", "window creation failed");
        platform_shutdown();
        return 1;
    }

    Renderer renderer;
    if (!renderer.initialize(window.native_handle())) {
        log(LogLevel::Error, "fadub", "renderer init failed");
        platform_shutdown();
        return 1;
    }

    Camera camera;
    camera.set_viewport(cfg.width, cfg.height);
    camera.set_position(0.0f, 0.0f);
    camera.set_zoom(1.0f);

    // World with a tile grid around the origin.
    World world;
    world.ensure_chunk(0, 0);
    world.ensure_chunk(1, 0);
    world.ensure_chunk(0, 1);
    world.ensure_chunk(-1, 0);
    world.ensure_chunk(0, -1);

    for (int dx = -4; dx <= 4; ++dx) {
        for (int dy = -4; dy <= 4; ++dy) {
            Tile* tile = world.get_tile(dx, dy);
            if (!tile) continue;
            tile->terrain_id = (dx == 0 && dy == 0) ? 1 :
                               ((dx*dx + dy*dy) <= 4) ? 1 :
                               ((dx*dx + dy*dy) <= 16) ? 2 : 3;
        }
    }

    IsometricMapRenderer map_renderer;
    Profiler profiler;

    bool running = true;
    u64 last_tick = platform_now_ms();

    window.set_key_callback([&](i32 key, i32 /*scancode*/, i32 action, i32 /*mods*/) {
        if (action != 1) return; // key down only
        const f32 move_step = 20.0f;
        const f32 zoom_step = 0.25f;
        switch (key) {
            case SDLK_W: case SDLK_UP:    camera.move(0.0f, -move_step); break;
            case SDLK_S: case SDLK_DOWN:  camera.move(0.0f,  move_step); break;
            case SDLK_A: case SDLK_LEFT:  camera.move(-move_step, 0.0f); break;
            case SDLK_D: case SDLK_RIGHT: camera.move( move_step, 0.0f); break;
            case SDLK_EQUALS:
            case SDLK_KP_PLUS:            camera.set_zoom(camera.zoom() + zoom_step); break;
            case SDLK_MINUS:
            case SDLK_KP_MINUS:           camera.set_zoom(camera.zoom() - zoom_step); break;
            case SDLK_ESCAPE:             running = false; break;
            default: break;
        }
    });

    while (running) {
        u64 now = platform_now_ms();
        f64 dt = (f64)(now - last_tick) / 1000.0;
        last_tick = now;

        running = window.poll_events();
        if (!running) break;

        const bool* keys = SDL_GetKeyboardState(nullptr);
        const f32 pan_speed = 200.0f * (f32)dt;
        if (keys[SDL_SCANCODE_W] || keys[SDL_SCANCODE_UP])    camera.move(0.0f, -pan_speed);
        if (keys[SDL_SCANCODE_S] || keys[SDL_SCANCODE_DOWN])  camera.move(0.0f,  pan_speed);
        if (keys[SDL_SCANCODE_A] || keys[SDL_SCANCODE_LEFT])  camera.move(-pan_speed, 0.0f);
        if (keys[SDL_SCANCODE_D] || keys[SDL_SCANCODE_RIGHT]) camera.move( pan_speed, 0.0f);

        {
            auto guard = profiler.timer("frame_total");
            renderer.begin_frame();

            SpriteBatch batch;
            batch.begin();
            map_renderer.render(camera,
                                [&](i32 tx, i32 ty) -> u32 {
                                    Tile const* tile = world.get_tile(tx, ty);
                                    return tile ? tile->terrain_id : 0;
                                },
                                batch);
            batch.end();

            renderer.end_frame();
        }
        profiler.end_frame();
    }

    renderer.shutdown();
    window.destroy();
    platform_shutdown();

    log(LogLevel::Info, "fadub", "FaDUB Engine shutdown complete");
    return 0;
}
