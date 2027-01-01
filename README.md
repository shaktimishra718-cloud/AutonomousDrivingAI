# Autonomous Self-Driving Car Using Neuroevolution

A top-down 2D driving simulator in C++20 and Raylib, in which cars will learn to drive using a custom neural network evolved by a Genetic Algorithm (GA).

> **Status: work in progress.** The simulator, sensors and neural network are implemented. The GA and training are not built yet, so the cars do not learn to drive so far.

## Features

**Implemented**

- Seed-based procedural tracks using a Catmull–Rom spline, with validation checks
- Vehicle movement based on a simplified bicycle model
- Road-boundary collision handling
- Five distance sensors with visualisation
- Feed-forward neural network (6 → 8 → 2)
- Progress tracking along the centreline (initial version, still being tested)
- Manual driving controls

**Planned**

- Fitness function
- GA with elitism, tournament selection, uniform crossover and Gaussian mutation
- Population training, including headless mode
- Saving, loading and replaying trained models
- Fitness plots
- Evaluation on unseen tracks

## How it will work

```text
5 sensor distances + speed -> neural network -> steering + throttle
                                   ^
                 genetic algorithm evolves its weights
```

| Layer  | Size | Details |
|--------|------|---------|
| Input  | 6    | Five normalised sensor readings and normalised speed |
| Hidden | 8    | Tanh |
| Output | 2    | Steering (tanh), throttle (sigmoid) |

The network has 74 trainable parameters (weights and biases).

## Requirements

- C++20 compiler (developed with MSVC)
- CMake
- Raylib 5.5 (integrated through CMake)

## Build

From the project root:

```bash
cmake -S . -B build
cmake --build build --config Debug
```

Then run the simulator executable from the `build` directory. With the Visual Studio generator it is usually inside `build/Debug/`.

## Controls

| Key   | Action             |
|-------|--------------------|
| W     | Accelerate forward |
| S     | Reverse            |
| A / D | Steer left / right |
| Space | Brake              |

## Tests

Separate test programs in `tests/` cover the track, neural network and progress tracker. They are built with CMake and can be run from the build output directory.

## Project structure

```text
include/    Header files
src/        Source files
tests/      Test programs
scripts/    Plotting script (plot_fitness.py)
```

## Roadmap

1. Strengthen progress-tracker tests
2. Design the fitness function
3. Implement the GA
4. Train on the baseline oval track
5. Train and evaluate across multiple and unseen tracks

Possible later extensions: NEAT and a comparison with Reinforcement Learning.