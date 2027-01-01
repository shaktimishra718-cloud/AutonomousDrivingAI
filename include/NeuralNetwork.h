
#pragma once

#include <vector>

class NeuralNetwork {
private:
    static constexpr int INPUT_SIZE = 6;
    static constexpr int HIDDEN_SIZE = 8;
    static constexpr int OUTPUT_SIZE = 2;

    std::vector<std::vector<float>> weightsInputHidden;
    std::vector<float> biasHidden;

    std::vector<std::vector<float>> weightsHiddenOutput;
    std::vector<float> biasOutput;

    static float Tanh(float x);
    static float Sigmoid(float x);

public:
    NeuralNetwork();

    std::vector<float> FeedForward(
        const std::vector<float>& inputs
    );
    std::vector<float> GetWeights() const;
    void SetWeights(const std::vector<float>& weights);
};
