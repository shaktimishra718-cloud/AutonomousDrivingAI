# Autonomous Self-Driving Car Using Neuroevolution

**Tech Stack:** C++20 | Raylib 5.5 | CMake | MSVC

## 1. Development Environment
- [x] Install CMake
- [x] Install Git
- [x] Install MSVC compiler
- [x] Configure Raylib through CMake
- [x] Successfully compile and launch simulator

## 2. Procedural Track Generation
- [x] Generate random control points
- [x] Implement spline-based centreline
- [x] Generate inner and outer boundaries
- [] Validate track geometry
- [ ] Implement checkpoints

## 3. Vehicle Physics
- [ ] Vehicle movement
- [ ] Acceleration and braking
- [ ] Steering and bicycle model
- [ ] Friction and speed limits

## 4. Collision Detection
- [ ] Track boundary collision
- [ ] Vehicle reset
- [ ] Collision penalties

## 5. Sensor System
- [ ] Implement raycasting
- [ ] Five directional distance sensors
- [ ] Normalize sensor inputs

## 6. Neural Network
- [ ] Implement feedforward network
- [ ] Architecture: 6 → 8 → 6 → 2
- [ ] Activation functions
- [ ] Weight and bias management

## 7. AI Vehicle Controller
- [ ] Connect sensors to neural network
- [ ] Steering and throttle outputs
- [ ] Test AI-controlled vehicle

## 8. Fitness Function
- [ ] Track progress measurement
- [ ] Checkpoint rewards
- [ ] Speed and time rewards
- [ ] Collision penalties

## 9. Genetic Algorithm
- [ ] Population initialization
- [ ] Fitness-based selection
- [ ] Crossover
- [ ] Mutation
- [ ] Elitism

## 10. Population Simulation
- [ ] Multiple AI vehicles
- [ ] Generation management
- [ ] Training controls

## 11. Analytics
- [ ] Save fitness history
- [ ] Plot fitness graphs
- [ ] Visualize best-performing vehicle

## 12. Model Persistence
- [ ] Save trained genomes
- [ ] Load trained genomes
- [ ] Replay best-performing AI

## 13. Generalization Testing
- [ ] Train on multiple generated tracks
- [ ] Test on unseen tracks
- [ ] Measure generalization performance

## 14. Advanced Research Extensions
- [ ] NEAT implementation
- [ ] Headless training
- [ ] Multithreaded training
- [ ] Advanced vehicle dynamics
- [ ] Algorithm and hyperparameter comparisons

---

## Project Development Rules
1. Explain every command and its purpose before execution.
2. Implement and test components incrementally.
3. Build the neural network and genetic algorithm from scratch.
4. Keep track generation independent of AI and vehicle physics.
5. Test generalization on unseen tracks.

**Current focus:** Successfully launch the initial Raylib simulator.
