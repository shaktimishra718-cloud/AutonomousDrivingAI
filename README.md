# Autonomous Self-Driving Car Using Neuroevolution

A top-down 2D driving simulator in **C++20** and **Raylib**, where a custom neural network will learn to drive using a **Genetic Algorithm**.

> **Status: work in progress.** The simulator, neural network, fitness function and standalone GA are built. The GA is not yet connected to the simulator, so training has not started.

## Goal

Evolve a driver that completes procedurally generated tracks, including tracks it never saw during training.

## How it works

```text
5 sensor distances + speed -> neural network (6-8-2) -> steering + throttle
```

The genetic algorithm evolves the network's 74 weights and biases. No backpropagation is used. Hidden and steering neurons use tanh; throttle uses sigmoid.

## Features

**Built**

- Seed-based procedural tracks using Catmull-Rom splines
- Simplified bicycle-model vehicle with manual driving
- Five distance sensors with visualisation
- Custom feed-forward neural network with weight import and export
- Progress tracking with lap, wrong-way and stall detection
- Fitness based on lap progress, with completion and time bonuses
- Genetic algorithm (tested on its own)

**Next**

- Connect the GA to the simulator and train
- Save and replay the best model
- Plot fitness history
- Test on multiple and unseen tracks

## Genetic algorithm settings

These are starting values and have not been tuned through training.

| Setting | Value |
|---|---|
| Population | 100 |
| Selection | Tournament (size 5) |
| Crossover | Uniform |
| Mutation | Gaussian (10% per parameter, std. dev. 0.2) |
| Elites | 5 |

## Build

Requires a C++20 compiler (developed with MSVC), CMake and Raylib 5.5.

```bash
cmake -S . -B build
cmake --build build --config Debug
```

Run the simulator from the `build` directory (with Visual Studio, usually `build/Debug/`).

## Controls

| Key | Action |
|---|---|
| W | Accelerate |
| S | Reverse |
| A / D | Steer left / right |
| Space | Brake |

## Project structure

```text
include/    Header files
src/        Source files
tests/      Test programs
scripts/    Fitness plotting script
```