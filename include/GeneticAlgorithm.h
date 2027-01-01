
#pragma once

#include <vector>
#include <random>

class GeneticAlgorithm {
private:

    struct Individual {
        std::vector<float> weights;
        float fitness = 0.0f;
    };

    // GA configuration
    static constexpr int POPULATION_SIZE = 100;
    static constexpr int NUM_WEIGHTS = 74;
    static constexpr int ELITE_COUNT = 5;
    static constexpr int TOURNAMENT_SIZE = 5;

    static constexpr float MUTATION_RATE = 0.10f;
    static constexpr float MUTATION_STRENGTH = 0.20f;

    std::vector<Individual> population;

    std::mt19937 rng;

public:

    GeneticAlgorithm();
    void SetFitness(int index, float fitness);
    void SortPopulation();

    std::vector<float> GetBestWeights() const;
    std::vector<float> TournamentSelection();
    std::vector<float> Crossover(
    const std::vector<float>& parentA,
    const std::vector<float>& parentB
    );
    void Mutate(std::vector<float>& weights);
    void CreateNextGeneration();
    int GetPopulationSize() const;
    int GetWeightCount(int index) const;
    float GetBestFitness() const;
    float GetFitness(int index) const;
    std::vector<float> GetIndividualWeights(int index) const;
};

