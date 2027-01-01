#pragma once

class FitnessFunction {

public:

    static float Calculate(
        float progress,
        float trackLength,
        bool lapCompleted,
        float elapsedTime,
        float maxTime
    );

};