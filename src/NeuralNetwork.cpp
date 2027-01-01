
#include "NeuralNetwork.h"
#include <cmath>
#include <random>
#include <stdexcept>

NeuralNetwork::NeuralNetwork() {

    // Random number generator
    std::random_device rd;
    std::mt19937 gen(rd());

    // Xavier initialization limits
    float limitIH = std::sqrt(6.0f / (6 + 8));
    float limitHO = std::sqrt(6.0f / (8 + 2));

    std::uniform_real_distribution<float> distIH(-limitIH, limitIH);
    std::uniform_real_distribution<float> distHO(-limitHO, limitHO);

    // Initialize input-to-hidden weights
    weightsInputHidden.resize(8, std::vector<float>(6));

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 6; j++) {
            weightsInputHidden[i][j] = distIH(gen);
        }
    }

    // Initialize hidden biases
    biasHidden.resize(8, 0.0f);

    // Initialize hidden-to-output weights
    weightsHiddenOutput.resize(2, std::vector<float>(8));

    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 8; j++) {
            weightsHiddenOutput[i][j] = distHO(gen);
        }
    }

    // Initialize output biases
    biasOutput.resize(2, 0.0f);
}

float NeuralNetwork::Tanh(float x) {
    return std::tanh(x);
}

float NeuralNetwork::Sigmoid(float x) {
    return 1.0f / (1.0f + std::exp(-x));
}

std::vector<float> NeuralNetwork::FeedForward(
    const std::vector<float>& inputs
) {

    if (inputs.size() != INPUT_SIZE) {
        throw std::invalid_argument("Neural network requires 6 inputs");
    }

    // Hidden layer
    std::vector<float> hidden(HIDDEN_SIZE);

    for (int i = 0; i < HIDDEN_SIZE; i++) {

        float sum = biasHidden[i];

        for (int j = 0; j < INPUT_SIZE; j++) {
            sum += weightsInputHidden[i][j] * inputs[j];
        }

        hidden[i] = Tanh(sum);
    }

    // Output layer
    std::vector<float> outputs(OUTPUT_SIZE);

    // Steering
    float steeringSum = biasOutput[0];

    for (int i = 0; i < HIDDEN_SIZE; i++) {
        steeringSum += weightsHiddenOutput[0][i] * hidden[i];
    }

    outputs[0] = Tanh(steeringSum);

    // Throttle
    float throttleSum = biasOutput[1];

    for (int i = 0; i < HIDDEN_SIZE; i++) {
        throttleSum += weightsHiddenOutput[1][i] * hidden[i];
    }

    outputs[1] = Sigmoid(throttleSum);

    return outputs;
}

// Extract all 74 parameters into a single vector
std::vector<float> NeuralNetwork::GetWeights() const {

    std::vector<float> weights;
    weights.reserve(74);

    // 1. Input-to-hidden weights: 48
    for (const auto& neuron : weightsInputHidden) {
        for (float weight : neuron) {
            weights.push_back(weight);
        }
    }

    // 2. Hidden biases: 8
    for (float bias : biasHidden) {
        weights.push_back(bias);
    }

    // 3. Hidden-to-output weights: 16
    for (const auto& neuron : weightsHiddenOutput) {
        for (float weight : neuron) {
            weights.push_back(weight);
        }
    }

    // 4. Output biases: 2
    for (float bias : biasOutput) {
        weights.push_back(bias);
    }

    return weights;
}

// Restore all 74 parameters from a vector
void NeuralNetwork::SetWeights(const std::vector<float>& weights) {

    if (weights.size() != 74) {
        throw std::invalid_argument(
            "Neural network requires exactly 74 parameters"
        );
    }

    std::size_t index = 0;

    // 1. Input-to-hidden weights: 48
    for (auto& neuron : weightsInputHidden) {
        for (float& weight : neuron) {
            weight = weights[index++];
        }
    }

    // 2. Hidden biases: 8
    for (float& bias : biasHidden) {
        bias = weights[index++];
    }

    // 3. Hidden-to-output weights: 16
    for (auto& neuron : weightsHiddenOutput) {
        for (float& weight : neuron) {
            weight = weights[index++];
        }
    }

    // 4. Output biases: 2
    for (float& bias : biasOutput) {
        bias = weights[index++];
    }
}
