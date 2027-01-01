
#include "NeuralNetwork.h"
#include <iostream>
#include <vector>

int main() {

    NeuralNetwork network;

    // Five sensor readings + normalized speed
    std::vector<float> inputs = {
        0.8f, 0.6f, 0.3f, 0.6f, 0.8f, 0.5f
    };

    std::vector<float> outputs = network.FeedForward(inputs);

    std::cout << "Neural Network Test\n";
    std::cout << "-------------------\n";

    std::cout << "Steering: " << outputs[0] << '\n';
    std::cout << "Throttle: " << outputs[1] << '\n';

    return 0;
}
