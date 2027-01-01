#include "ProgressTracker.h"
#include "Track.h"

#include <iostream>
#include <cassert>
#include <cmath>
#include <vector>

// Calculate heading between two centreline points
float GetSegmentHeading(Vector2 a, Vector2 b) {

    float dx = b.x - a.x;
    float dy = b.y - a.y;

    return atan2f(dy, dx);
}

// =====================================
// TEST 1: FORWARD PROGRESS
// =====================================

void TestForwardProgress() {

    Track track(12345);
    ProgressTracker tracker;

    const auto& points = track.GetCenterline();

    float heading = GetSegmentHeading(points[0], points[1]);

    tracker.Update(points[0], heading, 0.0f, 0.016f, track);

    tracker.Update(points[1], heading, 100.0f, 0.016f, track);

    assert(tracker.GetProgress() > 0.0f);

    std::cout << "Forward progress test passed\n";
}

// =====================================
// TEST 2: REVERSE PROGRESS
// =====================================

void TestReverseProgress() {

    Track track(12345);
    ProgressTracker tracker;

    const auto& points = track.GetCenterline();

    float heading = GetSegmentHeading(points[0], points[1]);

    tracker.Update(points[0], heading, 0.0f, 0.016f, track);

    tracker.Update(points[1], heading, 100.0f, 0.016f, track);

    float forwardProgress = tracker.GetProgress();

    tracker.Update(points[0], heading, -100.0f, 0.016f, track);

    assert(tracker.GetProgress() < forwardProgress);

    std::cout << "Reverse progress test passed\n";
}

// =====================================
// TEST 3: LAP COMPLETION
// =====================================

void TestLapCompletion() {

    Track track(12345);
    ProgressTracker tracker;

    const auto& points = track.GetCenterline();

    tracker.Update(
        points[0],
        GetSegmentHeading(points[0], points[1]),
        0.0f,
        0.016f,
        track
    );

    for (std::size_t i = 1; i < points.size(); i++) {

        std::size_t nextIndex = (i + 1) % points.size();

        float heading = GetSegmentHeading(
            points[i],
            points[nextIndex]
        );

        tracker.Update(
            points[i],
            heading,
            100.0f,
            0.016f,
            track
        );
    }

    // Cross the start line in the forward direction
    float finalHeading = GetSegmentHeading(
        points.back(),
        points[0]
    );

    tracker.Update(
        points[0],
        finalHeading,
        100.0f,
        0.016f,
        track
    );

    assert(tracker.IsLapCompleted());

    std::cout << "Lap completion test passed\n";
}

// =====================================
// TEST 4: WRONG-WAY DETECTION
// =====================================

void TestWrongWayDetection() {

    Track track(12345);
    ProgressTracker tracker;

    const auto& points = track.GetCenterline();

    float heading = GetSegmentHeading(points[0], points[1]);

    tracker.Update(points[0], heading, 0.0f, 0.016f, track);

    // Negative speed means reversing against track direction
    for (int i = 0; i < 100; i++) {

        tracker.Update(
            points[0],
            heading,
            -100.0f,
            0.016f,
            track
        );
    }

    assert(tracker.IsWrongWay());

    std::cout << "Wrong-way detection test passed\n";
}

// =====================================
// TEST 5: STALL DETECTION
// =====================================

void TestStallDetection() {

    Track track(12345);
    ProgressTracker tracker;

    const auto& points = track.GetCenterline();

    float heading = GetSegmentHeading(points[0], points[1]);

    tracker.Update(points[0], heading, 0.0f, 0.016f, track);

    // Vehicle remains stationary for more than 3 seconds
    for (int i = 0; i < 250; i++) {

        tracker.Update(
            points[0],
            heading,
            0.0f,
            0.016f,
            track
        );
    }

    assert(tracker.IsStalled());

    std::cout << "Stall detection test passed\n";
}

// =====================================
// MAIN
// =====================================

int main() {

    std::cout << "\nRunning ProgressTracker tests...\n\n";

    TestForwardProgress();
    TestReverseProgress();
    TestLapCompletion();
    TestWrongWayDetection();
    TestStallDetection();

    std::cout << "\nAll ProgressTracker tests passed!\n";

    return 0;
}