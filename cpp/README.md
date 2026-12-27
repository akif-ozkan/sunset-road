# Sunset Road — C++ 3D Prototype (Raylib)

A native C++20 3D endless highway prototype scaffold that lives alongside the live web game (`index.html` stays untouched).

## Build & Run on macOS

```bash
brew install raylib cmake
cd cpp
cmake -B build && cmake --build build
./build/sunset_road
```

## Controls

- `A` / `D` or `←` / `→` — Steer
- `W` / `↑` — Accelerate
- `S` / `↓` — Brake
- `Space` — Nitro Boost
- `R` — Restart after crash
