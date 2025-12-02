# Green Energy City Scene

An OpenGL/GLUT program that renders an animated eco-friendly cityscape with interactive controls. Core logic lives in [green_energy_scene.cpp](green_energy_scene.cpp).

## Features
- Rotating wind turbines, drifting clouds, and floating hot-air balloons (daytime only).
- Solar panel farm with sheared panels for pseudo-3D.
- Eco-house, trees, sun/moon with smooth algorithmic primitives.
- Keyboard toggles for turbine motion, day/night palette, and cloud speed cycling.

## Algorithms & Transformations
- DDA, Bresenham, and Midpoint circle algorithms for crisp vector art.
- Translation, rotation, scaling, and shearing provide animation and perspective cues.

## Prerequisites
- OpenGL, GLUT/FreeGLUT development headers and libraries.
- C++17-capable compiler toolchain.

## Build & Run
```sh
g++ green_energy_scene.cpp -lGL -lGLU -lglut -o green_energy_scene
./green_energy_scene
```

## Controls
- `S` — toggle turbine rotation.
- `D` — switch day/night mode.
- `C` — cycle cloud speed (1× → 2× → 3×).
- `Esc` — exit application.

## Project Layout
- [green_energy_scene.cpp](green_energy_scene.cpp) — complete scene setup, rendering callbacks, and animation loop.

![alt text](image.png)