#include "gpu_device.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_gpu.h>

#include "log.h"

namespace fadub {

bool gpu_device_create(GpuDevice& dev, SDL_Window* window) {
    SDL_GPUDevice* device = SDL_CreateGPUDevice(
        SDL_GPU_SHADERFORMAT_DXIL | SDL_GPU_SHADERFORMAT_MSL |
            SDL_GPU_SHADERFORMAT_SPIRV,
        true,   // debug_mode
        nullptr);
    if (!device) {
        log(LogLevel::Error, "gpu", SDL_GetError());
        return false;
    }

    if (!SDL_ClaimWindowForGPUDevice(device, window)) {
        log(LogLevel::Error, "gpu", SDL_GetError());
        SDL_DestroyGPUDevice(device);
        return false;
    }

    dev.device = device;
    log(LogLevel::Info, "gpu", "GPU device created");
    return true;
}

void gpu_device_destroy(GpuDevice& dev) {
    if (dev.device) {
        SDL_DestroyGPUDevice(dev.device);
        dev.device = nullptr;
    }
    dev.cmd = nullptr;
    dev.swapchain = nullptr;
}

bool gpu_begin_frame(GpuDevice& dev, SDL_Window* window) {
    dev.cmd = SDL_AcquireGPUCommandBuffer(dev.device);
    if (!dev.cmd) {
        log(LogLevel::Error, "gpu", SDL_GetError());
        return false;
    }
    if (!SDL_WaitAndAcquireGPUSwapchainTexture(dev.cmd, window,
                                               &dev.swapchain,
                                               &dev.swapchain_w,
                                               &dev.swapchain_h)) {
        dev.swapchain = nullptr;
    }
    return true;
}

void gpu_end_frame(GpuDevice& dev) {
    if (dev.cmd) {
        SDL_SubmitGPUCommandBuffer(dev.cmd);
        dev.cmd = nullptr;
    }
    dev.swapchain = nullptr;
}

} // namespace fadub
