
cmake_minimum_required(VERSION 3.20)

project(AutonomousDrivingAI LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 5.5
)

FetchContent_MakeAvailable(raylib)

# =====================================
# MAIN SIMULATOR
# =====================================

add_executable(AutonomousDrivingAI
    src/main.cpp
    src/Track.cpp
    src/Vehicle.cpp
    src/Sensor.cpp
    src/NeuralNetwork.cpp
    src/GeneticAlgorithm.cpp
    src/Simulation.cpp
    src/ProgressTracker.cpp
    src/FitnessFunction.cpp
)

target_include_directories(AutonomousDrivingAI
    PRIVATE include
)

target_link_libraries(AutonomousDrivingAI
    PRIVATE raylib
)

# =====================================
# TRACK VALIDATION TESTS
# =====================================

add_executable(TrackTests
    tests/TrackTests.cpp
    src/Track.cpp
)

target_include_directories(TrackTests PRIVATE include)
target_link_libraries(TrackTests PRIVATE raylib)

# =====================================
# PROGRESS TRACKER TESTS
# =====================================

add_executable(ProgressTrackerTests
    tests/ProgressTrackerTests.cpp
    src/ProgressTracker.cpp
    src/Track.cpp
)

target_include_directories(ProgressTrackerTests PRIVATE include)
target_link_libraries(ProgressTrackerTests PRIVATE raylib)

# =====================================
# NEURAL NETWORK TESTS
# =====================================

add_executable(NeuralNetworkTests
    tests/NeuralNetworkTests.cpp
    src/NeuralNetwork.cpp
)

target_include_directories(NeuralNetworkTests PRIVATE include)

# =====================================
# FITNESS FUNCTION TESTS
# =====================================

add_executable(FitnessFunctionTests
    tests/FitnessFunctionTests.cpp
    src/FitnessFunction.cpp
)

target_include_directories(FitnessFunctionTests PRIVATE include)
# =====================================
# GENETIC ALGORITHM TESTS
# =====================================

add_executable(GeneticAlgorithmTests
    tests/GeneticAlgorithmTests.cpp
    src/GeneticAlgorithm.cpp
)

target_include_directories(GeneticAlgorithmTests PRIVATE include)