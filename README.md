# Raylib Snake (C++)

A 2D grid-based Snake game built in C++ using **Raylib**, featuring wrap-around movement, tail history tracking, collision detection, sound effects, a sliding game-over popup, and instant restart.

## Overview of the Code
- **Grid & Rendering (`400x425` window):** Draws a `400x400` grid with `25px` cell steps, a `25px` bottom HUD strip for score and controls, a tapered tail tip via `DrawTriangle`, and a distinct head block.
- **Timing & Movement:** Uses `GetTime()` paired with `savestartReading` (`0.2s` step interval) to step movement cleanly and syncs the timer on game over and restart.
- **Body & Collision Tracking:** Tracks movement history in `HistoryX` and `HistoryY`, maintains segment coordinate pairs in `numberPairs`, spawns apples on unoccupied grid cells, and checks head-to-segment collisions.
- **Audio & Game-Over Flow:** Plays `apple.wav` on eating and `gameover.mp3` once on game over, animates a slide-in popup using `GetFrameTime()`, and resets round state when pressing `R`.

## Project Structure
- `main.cpp` (or your `.cpp` source file) — Game loop, grid rendering, movement, collisions, audio triggers, and restart logic
- `apple.wav` — Sound effect played when eating an apple
- `gameover.mp3` — Sound effect played on game over
- `README.md` — Project documentation

## Prerequisites & Setup
1. **C++ Compiler** supporting C++17 or newer (`g++` via MinGW-w64 on Windows, `g++` on Linux, or `clang++` with Homebrew `raylib` on macOS).
2. **Raylib** installed and linked properly for your environment.

## How to Build and Run

### Windows (g++ / MinGW — adjust include/lib paths if Raylib is installed elsewhere)
```bash
g++ main.cpp -o snake.exe -lraylib -lopengl32 -lgdi32 -lwinmm
./snake.exe
```

### Linux (g++)
```bash
g++ main.cpp -o snake -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./snake
```

### macOS (clang++ with Homebrew Raylib)
```bash
clang++ -std=c++17 -g -fsanitize=address main.cpp -o snake \
  -I$(brew --prefix raylib)/include \
  -L$(brew --prefix raylib)/lib \
  -lraylib \
  -framework OpenGL -framework IOKit -framework Cocoa -framework CoreVideo
./snake
```

> Make sure `apple.wav` and `gameover.mp3` are in the same working directory as the compiled executable when you run it so Raylib can load them.

## Controls
- **W / A / S / D** — Move Up / Left / Down / Right
- **R** — Restart after Game Over
- **Esc** — Close window