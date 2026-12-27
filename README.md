# Padma Bridge 3D Driving Simulator

A university Computer Graphics laboratory project: a native C++17 and
FreeGLUT driving game inspired by the Padma Multipurpose Bridge. It uses
procedurally modeled OpenGL geometry, perspective 3D rendering, dynamic
vehicle movement, traffic, a toll payment checkpoint, a bridge/railway/river
scene, and an in-game HUD. No asset downloads are required.

## Features

- 3D fixed-function OpenGL scene, depth testing, double buffering, lighting,
  perspective and orthographic projections.
- Driving physics with simultaneous keyboard input, acceleration, braking,
  reverse, steering, drag, grip changes in rain, fuel and vehicle health.
- Toll stop-and-pay checkpoint: stop below 1 km/h in the payment zone and
  press E. Illustrative gameplay private-car toll is 750 BDT. Payment is
  debited exactly once and opens the boom barrier.
- Procedural bridge piers, steel truss-like members, divided highway, lower
  railway, animated green/red train, river boats, village roadside scenery,
  streetlights, rain and fog.
- Traffic vehicles, basic following behavior, collision damage, penalties,
  pause, mission completion, multiple cameras, mouse look/zoom, and HUD.
- Menu supports mission, free-drive, demo-drive, color choice, and controls.

## Requirements and installation (Fedora)

```sh
sudo dnf install gcc-c++ freeglut-devel mesa-libGL-devel mesa-libGLU-devel cmake make
```

Build with CMake:

```sh
cmake -S . -B build
cmake --build build -j
./build/PadmaBridgeSimulator
```

Or build directly with Make:

```sh
make
./PadmaBridgeSimulator
make test
```

Equivalent direct compile:

```sh
g++ -std=c++17 main.cpp src/*.cpp -Iinclude -o PadmaBridgeSimulator -lglut -lGLU -lGL
```

The same CMake project can be opened as a folder in Visual Studio Code with
the CMake Tools extension, or imported into Code::Blocks as a CMake project.
If an IDE is installed as Flatpak and cannot see host development headers,
build and launch from the native Fedora terminal.

## Controls

| Key | Action |
|---|---|
| W / Up | Accelerate |
| S / Down | Brake, then reverse when stopped |
| A/D / Left/Right | Steer |
| Space | Handbrake |
| I | Start/stop engine |
| E | Pay toll / interact |
| C | Cycle chase, cockpit, hood, top-down, cinematic, free cameras |
| Mouse drag / wheel | Look around / zoom |
| V | Rear view |
| L | Headlights |
| Q / F / B | Left / right indicator / hazards |
| K / G | Toggle rain / fog |
| N / J | Night / day |
| T | Toggle traffic |
| M | Toggle minimap |
| P | Pause |
| R | Restart mission |
| F1 | Help |
| F2 | Toggle demonstration setting |
| F3 | Debug overlay |
| F11 | Fullscreen |
| ESC | Return to menu (ESC exits from menu) |

## Project layout

- `main.cpp`: FreeGLUT callbacks, game loop and input.
- `include/Simulation.h`, `src/Simulation.cpp`: simulation state, controls,
  simplified kinematic vehicle physics, toll payment, traffic, collisions,
  fuel and mission state.
- `include/Renderer.h`, `src/Renderer.cpp`: primitive geometry, camera,
  lighting, environment, menu and HUD.
- `tests/simulation_tests.cpp`: headless non-rendering logic tests.
- `CMakeLists.txt` / `Makefile`: native build and test targets.
- `PROGRESS.md`: implementation and known-limit checklist.

## Algorithms and graphics concepts

**Vehicle movement.** The simulator integrates acceleration, braking and
drag using elapsed seconds (`v += a*dt`, `z += v*dt`). Steering changes the
heading and translates the vehicle along that heading. Speed is stored in
meters/second and the HUD converts it to km/h. This is a beginner-friendly
kinematic approximation rather than a full tire-force model.

**Toll.** Payment is accepted only when the player is within 5 world units of
the payment marker and below 1 km/h. The paid flag gates the balance debit,
so repeated key presses cannot charge twice. An unpaid car is clamped before
the barrier. The animated barrier rotates around its hinge.

**Traffic and collision.** AI cars use fixed lanes and moderate speed changes
when another car is close ahead. Vehicle contact uses axis-aligned bounds in
the road plane; cooldown limits repeated impact damage. This is deliberately
simple and does not implement full oriented-box separating-axis tests.

**Bridge and animation.** Repeated pier/truss members and sleepers are
hierarchically positioned with matrix transforms. The train and boats advance
with elapsed time; wheel and rain visuals use procedural geometry.

**Transforms.** Translation adds a position vector. Rotation around Y uses
`x' = x cos(a) + z sin(a)` and `z' = -x sin(a) + z cos(a)`. Scaling
multiplies each local coordinate by its scale. `glPushMatrix`/`glPopMatrix`
compose the vehicle's local transforms.

**Projection and camera.** Perspective projection uses `gluPerspective`,
which scales apparent size approximately with `1/depth`. `gluLookAt` builds
the viewing transform from the eye, target and up vectors. HUD/menu use
`gluOrtho2D` so their coordinates are independent of perspective.

**Water.** Boat bobbing uses `sin(time + phase)`. A production extension can
apply `y = A sin(kx*x + kz*z + omega*t)` to a subdivided water mesh; the
current lightweight river uses colored planes and animated boats to keep
integrated-GPU rendering inexpensive.

## Design and limitations

The code separates simulation and rendering, uses structs to encapsulate
vehicle/traffic state and a simulation class to own gameplay state. It is
small enough to explain during a lab viva. Current scope is a playable
demonstration, not a fully realistic simulator: bridge geometry is a repeated
stylized truss, traffic has simple lane behavior, no full OBB/swept collision
system, and graphical menu options are intentionally limited. Full-length
mode, detailed weather/time cycle, accurate train track steering, persistent
high-score file, audio, detailed damage visuals, and advanced mission event
statistics are not implemented yet.

## Viva topics

See [docs/VivaQuestions.md](docs/VivaQuestions.md) for questions and answers.
