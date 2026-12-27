# FaDUB Engine — Project Status

## Status
Stages 1–5 core systems implemented; Profiler done; 17/17 unit tests passing.
Build: Debug, MinGW-w64 g++ 13.2, CMake 4.3.3, SDL3 3.4.2.
Target: `FaDUB.exe` builds and runs cleanly in `D:\FaDUK\build\bin\`.
Tests: `FaDUBTests.exe` builds and 17/17 pass.

## Implemented systems
- Engine Core: types (EntityId, Handle, TileCoord, WorldPos, AABB), math (isometric projection, tile<->screen), logging.
- Platform: SDL3 init/shutdown, window creation, event polling (quit, resize, keys).
- Graphics: SDL GPU device creation, command buffer, swapchain acquire/submit, sprite batcher, texture atlas stub, Camera (orthographic 2.5D, zoom, world<->screen), IsometricMapRenderer (visible-tile culling, per-terrain coloring).
- World: chunked tile grid (32x32 tiles), negative-coordinate support, lazy chunk loading.
- Entities: EntityManager with stable EntityId (index+generation) and object-pool recycling; ComponentStorage SoA per component type.
- Physics: SpatialHash broad-phase grid, AABB narrow-phase test.
- Assets: AssetManager with typed handles, ref counting, name->handle lookup.
- Simulation: FixedTimestep (60 UPS, accumulator, interpolation, pause/speed/step, tick-accumulator cap to prevent spiral of death), Simulation driver (deterministic command queue, registered systems, tick loop), SleepWakeManager (active/sleeping partition, wake queue).
- Inventory: Inventory with fixed slots, stackable items, insert/remove/count/free_space (resource conservation verified by tests).
- Recipes: Recipe struct (inputs/outputs/byproducts, craft time, energy).
- Machine: Machine component (recipe, progress, craft time, energy, powered/enabled, input/output inventory, waiting/output-full hints).
- Transport: TransportLine (O(1) shared flow offset for homogeneous segments, item offsets along line, insert at input / extract at output, blocking), TransportSystem (per-belt line registry, only affected lines rebuilt on topology change, advance_all per tick).
- Electricity: ElectricNetwork (aggregate production/consumption/storage per network, stored energy deficit coverage), ElectricSystem (entity->network map, per-network update, no per-pair iteration).
- Fluids: FluidSegment (shared segment volume/capacity, add/remove with conservation, merge with incompatible-fluid rejection, split), FluidSystem (per-segment topology, only affected segments merged/split).
- Profiler: named samples with min/max/avg/last, ScopedTimer RAII guards, rolling frame-time history, wired into main loop ("frame_total" sample).
- Tests: 17 unit tests (isometric round-trip, entity lifecycle/pooling, inventory conservation, machine recipe/progress, transport insert/advance/extract/blocking, fluid add/remove/merge/no-mixing, sleep/wake partition and system execution, deterministic tick count). All passing.

## Build instructions (Windows 11 / MinGW)
Prerequisites (already installed in this env):
- CMake 4.3.3 at C:\Program Files\CMake\bin\cmake.exe
- MinGW-w64 g++ 13.2 at C:\w64devkit\bin\g++.exe
- SDL3 3.4.2 via msys64 pacman (`mingw-w64-x86_64-sdl3`); CMake config at
  C:\msys64\mingw64\lib\cmake\SDL3

Configure (run once):
```
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Debug ^
  -DCMAKE_PREFIX_PATH="C:/msys64/mingw64" ^
  -DCMAKE_C_COMPILER="C:/w64devkit/bin/gcc.exe" ^
  -DCMAKE_CXX_COMPILER="C:/w64devkit/bin/g++.exe" ^
  -DCMAKE_MAKE_PROGRAM="C:/w64devkit/bin/make.exe"
```
Build:
```
cmake --build build --config Debug -j<N>   (e.g. -j12 for Ryzen 5 5500)
```
Run:
```
.\build\bin\FaDUB.exe
.\build\bin\FaDUBTests.exe
```
Controls in demo: WASD/arrows pan camera, +/- zoom, ESC quit.

## Remaining (per roadmap)
- Save/load (versioned, temp file, integrity check, restore links/spatial indexes).
- Audio.
- Level Editor (uses public engine API, editor↔play toggle).
- Benchmarks (1k/10k/50k/100k objects, scenarios, CSV/JSON output).
- Multithreading (Job system) + determinism test (single vs multi worker hash).
- Demo factory (ore→mine→belt→furnace→plate→assembler→product).
- Docs + final Windows 11 build instructions.

## Known TODOs
- Replace flat tile quads with proper isometric diamond + texture atlas rendering.
- GPU pipeline/shaders (currently swapchain acquire/submit only, no draw calls).
- Wire simulation + machines + transport into main loop demo.
