#include "GeneticAlgorithm.h"

#include <iostream>
#include <cassert>
#include <vector>
#include <stdexcept>
void TestPopulationSize() {

    GeneticAlgorithm ga;

    assert(ga.GetPopulationSize() == 100);

    std::cout << "Population size test passed\n";
}

void TestIndividualWeightCount() {

    GeneticAlgorithm ga;

    for (int i = 0; i < ga.GetPopulationSize(); i++) {
        assert(ga.GetWeightCount(i) == 74);
    }

    std::cout << "Individual weight count test passed\n";
}

void TestFitnessSorting() {

    GeneticAlgorithm ga;

    ga.SetFitness(0, 100.0f);
    ga.SetFitness(1, 500.0f);
    ga.SetFitness(2, 300.0f);
    ga.SetFitness(3, 900.0f);
    ga.SetFitness(4, 200.0f);

    ga.SortPopulation();

    assert(ga.GetFitness(0) == 900.0f);
    assert(ga.GetFitness(1) == 500.0f);
    assert(ga.GetFitness(2) == 300.0f);
    assert(ga.GetBestFitness() == 900.0f);

    std::cout << "Fitness sorting test passed\n";
}

void TestCrossover() {

    GeneticAlgorithm ga;

    std::vector<float> parentA(74, 0.2f);
    std::vector<float> parentB(74, 0.8f);

    std::vector<float> child = ga.Crossover(parentA, parentB);

    assert(child.size() == 74);

    for (float weight : child) {
        assert(weight == 0.2f || weight == 0.8f);
    }

    std::cout << "Crossover test passed\n";
}


void TestMutation() {

    GeneticAlgorithm ga;

    std::vector<float> weights(74, 0.5f);

    ga.Mutate(weights);

    assert(weights.size() == 74);

    // Repeat mutation to make it highly likely that
    // at least one parameter changes.
    bool changed = false;

    for (int trial = 0; trial < 20; trial++) {

        std::vector<float> testWeights(74, 0.5f);

        ga.Mutate(testWeights);

        for (int i = 0; i < 74; i++) {
            if (testWeights[i] != 0.5f) {
                changed = true;
                break;
            }
        }

        if (changed) break;
    }

    assert(changed);

    std::cout << "Mutation test passed\n";
}

void TestInvalidMutationSize() {

    GeneticAlgorithm ga;

    std::vector<float> invalidWeights(50, 0.5f);

    bool exceptionCaught = false;

    try {
        ga.Mutate(invalidWeights);
    }
    catch (const std::invalid_argument&) {
        exceptionCaught = true;
    }

    assert(exceptionCaught);

    std::cout << "Invalid mutation size test passed\n";
}


void TestElitismAndGenerationReplacement() {

    GeneticAlgorithm ga;

    // Assign distinct fitness scores
    for (int i = 0; i < 100; i++) {
        ga.SetFitness(i, static_cast<float>(i));
    }

    // Store the five best individuals before generation update
    ga.SortPopulation();

    std::vector<std::vector<float>> eliteWeights;

    for (int i = 0; i < 5; i++) {
        eliteWeights.push_back(ga.GetIndividualWeights(i));
    }

    // Create the next generation
    ga.CreateNextGeneration();

    // Verify population size
    assert(ga.GetPopulationSize() == 100);

    // Verify elite weights are preserved
    for (int i = 0; i < 5; i++) {
        assert(ga.GetIndividualWeights(i) == eliteWeights[i]);
    }

    // Verify new offspring fitness is reset
    for (int i = 5; i < 100; i++) {
        assert(ga.GetFitness(i) == 0.0f);
    }

    std::cout << "Elitism and generation replacement test passed\n";
}


int main() {

    std::cout << "\nRunning Genetic Algorithm tests...\n\n";

    TestPopulationSize();
    TestIndividualWeightCount();
    TestFitnessSorting();  // Add this call
    TestCrossover();
    TestMutation();
    TestInvalidMutationSize();
    TestElitismAndGenerationReplacement();
    std::cout << "\nAll Genetic Algorithm tests passed!\n";

    return 0;
}
