#include "FitnessFunction.h"

#include <algorithm>

float FitnessFunction::Calculate(
    float progress,
    float trackLength,
    bool lapCompleted,
    float elapsedTime,
    float maxTime
) {

    // Validate input.
    if (trackLength <= 0.0f || maxTime <= 0.0f) {
        return 0.0f;
    }

    // Incomplete lap: reward forward progress.
    if (!lapCompleted) {
        return std::max(0.0f, progress);
    }

    // Completed lap: reward completion and speed.
    float completionTime = std::clamp(
        elapsedTime,
        0.0f,
        maxTime
    );

    float lapBonus = trackLength;

    float timeBonus = 0.5f * trackLength *
        (1.0f - completionTime / maxTime);

    return trackLength + lapBonus + timeBonus;
}