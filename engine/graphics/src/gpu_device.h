#pragma once

#include <SDL3/SDL_gpu.h>

#include "core_types.h"

namespace fadub {

struct GpuDevice {
    SDL_GPUDevice* device = nullptr;
    SDL_GPUCommandBuffer* cmd = nullptr;
    SDL_GPUTexture* swapchain = nullptr;
    Uint32 swapchain_w = 0;
    Uint32 swapchain_h = 0;
};

bool gpu_device_create(GpuDevice& dev, SDL_Window* window);
void gpu_device_destroy(GpuDevice& dev);
bool gpu_begin_frame(GpuDevice& dev, SDL_Window* window);
void gpu_end_frame(GpuDevice& dev);

} // namespace fadub
