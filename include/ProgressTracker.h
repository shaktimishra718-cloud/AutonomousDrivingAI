#pragma once

#include "raylib.h"
#include "Track.h"

#include <vector>
#include <cstddef>

class ProgressTracker {

private:

    // Projection information for the nearest centreline segment
    struct Projection {
        std::size_t segmentIndex;
        float t;
        float distanceAlongTrack;
        float distanceSquared;
        Vector2 tangent;
    };

    // Track geometry
    float trackLength;
    std::vector<float> cumulativeDistances;

    // Progress tracking
    float previousTrackDistance;
    float totalProgress;
    bool initialized;
    bool lapCompleted;

    // Wrong-way detection
    float wrongWayTime;
    bool wrongWay;

    // Stall detection
    float stallTime;
    bool stalled;

    // Starting thresholds (to be tuned experimentally)
    static constexpr int SEARCH_WINDOW = 5;
    static constexpr float MIN_WRONG_WAY_SPEED = 10.0f;
    static constexpr float WRONG_WAY_DURATION = 1.0f;
    static constexpr float STALL_DURATION = 3.0f;
    static constexpr float MIN_PROGRESS_PER_FRAME = 0.5f;

    // Build cumulative distances along the closed centreline
    void BuildTrackDistances(const std::vector<Vector2>& centerline);

    // Project position onto a centreline segment
    Projection ProjectOntoSegment(
        Vector2 position,
        const std::vector<Vector2>& centerline,
        std::size_t segmentIndex
    ) const;

    // Find nearest segment, globally or within a local window
    Projection FindClosestProjection(
        Vector2 position,
        const std::vector<Vector2>& centerline,
        bool searchAll
    ) const;

public:

    ProgressTracker();

    // Reset for a new vehicle evaluation
    void Reset();

    // Update tracking
    void Update(
        Vector2 position,
        float heading,
        float speed,
        float dt,
        const Track& track
    );

    // Getters
    float GetProgress() const;
    float GetTrackLength() const;

    bool IsLapCompleted() const;
    bool IsWrongWay() const;
    bool IsStalled() const;
};