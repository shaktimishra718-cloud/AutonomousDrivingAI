#include "FitnessFunction.h"

#include <iostream>
#include <cassert>
#include <cmath>

void TestPartialProgress() {

    float fitness = FitnessFunction::Calculate(
        1500.0f, 3000.0f, false, 20.0f, 60.0f
    );

    assert(fitness == 1500.0f);

    std::cout << "Partial progress test passed\n";
}

void TestNegativeProgress() {

    float fitness = FitnessFunction::Calculate(
        -500.0f, 3000.0f, false, 20.0f, 60.0f
    );

    assert(fitness == 0.0f);

    std::cout << "Negative progress test passed\n";
}

void TestLapCompletion() {

    float fitness = FitnessFunction::Calculate(
        3000.0f, 3000.0f, true, 60.0f, 60.0f
    );

    assert(std::abs(fitness - 6000.0f) < 0.001f);

    std::cout << "Lap completion test passed\n";
}

void TestCompletionTimeBonus() {

    float fastFitness = FitnessFunction::Calculate(
        3000.0f, 3000.0f, true, 20.0f, 60.0f
    );

    float slowFitness = FitnessFunction::Calculate(
        3000.0f, 3000.0f, true, 40.0f, 60.0f
    );

    assert(fastFitness > slowFitness);

    std::cout << "Completion time bonus test passed\n";
}

int main() {

    std::cout << "\nRunning Fitness Function tests...\n\n";

    TestPartialProgress();
    TestNegativeProgress();
    TestLapCompletion();
    TestCompletionTimeBonus();

    std::cout << "\nAll Fitness Function tests passed!\n";

    return 0;
}