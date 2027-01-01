

#include "NeuralNetwork.h"

#include <iostream>
#include <vector>
#include <cassert>
#include <stdexcept>

void TestFeedForward() {

    NeuralNetwork network;

    // Five sensor readings + normalized speed
    std::vector<float> inputs = {
        0.8f, 0.6f, 0.3f, 0.6f, 0.8f, 0.5f
    };

    std::vector<float> outputs = network.FeedForward(inputs);

    assert(outputs.size() == 2);

    // Steering must be between -1 and 1
    assert(outputs[0] >= -1.0f && outputs[0] <= 1.0f);

    // Throttle must be between 0 and 1
    assert(outputs[1] >= 0.0f && outputs[1] <= 1.0f);

    std::cout << "Feed-forward test passed\n";
    std::cout << "Steering: " << outputs[0] << '\n';
    std::cout << "Throttle: " << outputs[1] << '\n';
}

void TestWeightExtraction() {

    NeuralNetwork network;

    std::vector<float> weights = network.GetWeights();

    assert(weights.size() == 74);

    std::cout << "Weight extraction test passed\n";
}

void TestWeightRestoration() {

    NeuralNetwork network;

    std::vector<float> originalWeights = network.GetWeights();

    // Assign a known value to all 74 parameters
    std::vector<float> newWeights(74, 0.5f);

    network.SetWeights(newWeights);

    std::vector<float> restoredWeights = network.GetWeights();

    assert(restoredWeights == newWeights);

    // Restore original parameters
    network.SetWeights(originalWeights);

    assert(network.GetWeights() == originalWeights);

    std::cout << "Weight restoration test passed\n";
}

void TestInvalidWeightSize() {

    NeuralNetwork network;

    bool exceptionCaught = false;

    try {
        std::vector<float> invalidWeights(50, 0.5f);
        network.SetWeights(invalidWeights);
    }
    catch (const std::invalid_argument&) {
        exceptionCaught = true;
    }

    assert(exceptionCaught);

    std::cout << "Invalid weight size test passed\n";
}

int main() {

    std::cout << "\nRunning Neural Network tests...\n\n";

    TestFeedForward();
    TestWeightExtraction();
    TestWeightRestoration();
    TestInvalidWeightSize();

    std::cout << "\nAll Neural Network tests passed!\n";

    return 0;
}
