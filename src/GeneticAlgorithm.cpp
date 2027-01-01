
#include "GeneticAlgorithm.h"
#include <iostream>
#include <cassert>
#include <utility>
#include <random>
#include <algorithm>
#include <stdexcept>

GeneticAlgorithm::GeneticAlgorithm()
    : rng(std::random_device{}()) {

    population.reserve(POPULATION_SIZE);

    // Initialize population
    for (int i = 0; i < POPULATION_SIZE; i++) {

        Individual individual;
        individual.weights.resize(NUM_WEIGHTS);

        std::uniform_real_distribution<float> distribution(-1.0f, 1.0f);

        for (int j = 0; j < NUM_WEIGHTS; j++) {
            individual.weights[j] = distribution(rng);
        }

        individual.fitness = 0.0f;

        population.push_back(std::move(individual));
    }
}

void GeneticAlgorithm::SetFitness(int index, float fitness) {

    if (index < 0 || index >= static_cast<int>(population.size())) {
        throw std::out_of_range("Invalid individual index");
    }

    population[index].fitness = fitness;
}

void GeneticAlgorithm::SortPopulation() {

    std::sort(
        population.begin(),
        population.end(),
        [](const Individual& a, const Individual& b) {
            return a.fitness > b.fitness;
        }
    );
}

std::vector<float> GeneticAlgorithm::GetBestWeights() const {

    if (population.empty()) {
        throw std::runtime_error("Population is empty");
    }

    return population.front().weights;
}

float GeneticAlgorithm::GetBestFitness() const {

    if (population.empty()) {
        throw std::runtime_error("Population is empty");
    }

    return population.front().fitness;
}

std::vector<float> GeneticAlgorithm::TournamentSelection() {

    if (population.size() < TOURNAMENT_SIZE) {
        throw std::runtime_error(
            "Insufficient population for tournament selection"
        );
    }

    std::uniform_int_distribution<int> distribution(
        0, static_cast<int>(population.size()) - 1
    );

    int bestIndex = distribution(rng);

    for (int i = 1; i < TOURNAMENT_SIZE; i++) {

        int candidateIndex = distribution(rng);

        if (population[candidateIndex].fitness >
            population[bestIndex].fitness) {

            bestIndex = candidateIndex;
        }
    }

    return population[bestIndex].weights;
}

std::vector<float> GeneticAlgorithm::Crossover(
    const std::vector<float>& parentA,
    const std::vector<float>& parentB
) {

    if (parentA.size() != NUM_WEIGHTS ||
        parentB.size() != NUM_WEIGHTS) {

        throw std::invalid_argument(
            "Parents must have exactly 74 parameters"
        );
    }

    std::vector<float> child(NUM_WEIGHTS);

    std::bernoulli_distribution chooseParent(0.5);

    for (int i = 0; i < NUM_WEIGHTS; i++) {

        if (chooseParent(rng)) {
            child[i] = parentA[i];
        }
        else {
            child[i] = parentB[i];
        }
    }

    return child;
}

void GeneticAlgorithm::Mutate(std::vector<float>& weights) {

    if (weights.size() != NUM_WEIGHTS) {
        throw std::invalid_argument(
            "Individual must have exactly 74 parameters"
        );
    }

    std::bernoulli_distribution shouldMutate(MUTATION_RATE);

    std::normal_distribution<float> mutation(
        0.0f, MUTATION_STRENGTH
    );

    for (float& weight : weights) {

        if (shouldMutate(rng)) {
            weight += mutation(rng);
        }
    }
}

void GeneticAlgorithm::CreateNextGeneration() {

    if (population.size() != POPULATION_SIZE) {
        throw std::runtime_error(
            "Population size is incorrect"
        );
    }

    // Sort by fitness
    SortPopulation();

    std::vector<Individual> newPopulation;
    newPopulation.reserve(POPULATION_SIZE);

    // Preserve elites
    for (int i = 0; i < ELITE_COUNT; i++) {
        newPopulation.push_back(population[i]);
    }

    // Generate offspring
    while (newPopulation.size() < POPULATION_SIZE) {

        std::vector<float> parentA = TournamentSelection();
        std::vector<float> parentB = TournamentSelection();

        std::vector<float> child = Crossover(parentA, parentB);

        Mutate(child);

        Individual offspring;
        offspring.weights = std::move(child);
        offspring.fitness = 0.0f;

        newPopulation.push_back(std::move(offspring));
    }

    population = std::move(newPopulation);
}
int GeneticAlgorithm::GetPopulationSize() const {
    return static_cast<int>(population.size());
}

int GeneticAlgorithm::GetWeightCount(int index) const {

    if (index < 0 || index >= static_cast<int>(population.size())) {
        throw std::out_of_range("Invalid individual index");
    }

    return static_cast<int>(population[index].weights.size());
}

float GeneticAlgorithm::GetFitness(int index) const {

    if (index < 0 || index >= static_cast<int>(population.size())) {
        throw std::out_of_range("Invalid individual index");
    }

    return population[index].fitness;
}
std::vector<float> GeneticAlgorithm::GetIndividualWeights(int index) const {

    if (index < 0 || index >= static_cast<int>(population.size())) {
        throw std::out_of_range("Invalid individual index");
    }

    return population[index].weights;
}