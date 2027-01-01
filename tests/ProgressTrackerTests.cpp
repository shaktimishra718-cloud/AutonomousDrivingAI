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
Vector2 Interpolate(Vector2 a, Vector2 b, float t) {
    return {
        a.x + (b.x - a.x) * t,
        a.y + (b.y - a.y) * t
    };
}
// =====================================
// TEST 1: FORWARD PROGRESS
// =====================================

void TestForwardProgress() {

    Track track(12345);
    ProgressTracker tracker;

    const auto& points = track.GetCenterline();

    constexpr float SPEED = 100.0f;
    constexpr float STEP_DISTANCE = 5.0f;
    constexpr float DT = STEP_DISTANCE / SPEED;

    tracker.Update(
        points[0],
        GetSegmentHeading(points[0], points[1]),
        0.0f,
        DT,
        track
    );

    float previousProgress = tracker.GetProgress();

    for (std::size_t i = 0; i < points.size(); i++) {

        Vector2 a = points[i];
        Vector2 b = points[(i + 1) % points.size()];

        float dx = b.x - a.x;
        float dy = b.y - a.y;

        float segmentLength = sqrtf(dx * dx + dy * dy);

        int steps = static_cast<int>(
            ceilf(segmentLength / STEP_DISTANCE)
        );

        float heading = GetSegmentHeading(a, b);

        for (int j = 1; j <= steps; j++) {

            float t = static_cast<float>(j) / steps;

            Vector2 position = Interpolate(a, b, t);

            tracker.Update(
                position,
                heading,
                SPEED,
                DT,
                track
            );

            float currentProgress = tracker.GetProgress();

            assert(currentProgress >= previousProgress - 0.01f);

            previousProgress = currentProgress;
        }
    }

    assert(tracker.GetProgress() > 0.0f);

    std::cout << "Continuous forward progress test passed\n";
}

// =====================================
// TEST 2: REVERSE PROGRESS
// =====================================

void TestReverseProgress() {

    Track track(12345);
    ProgressTracker tracker;

    const auto& points = track.GetCenterline();

    constexpr float SPEED = 100.0f;
    constexpr float STEP_DISTANCE = 5.0f;
    constexpr float DT = STEP_DISTANCE / SPEED;

    // Establish initial position.
    float heading = GetSegmentHeading(points[0], points[1]);

    tracker.Update(points[0], heading, 0.0f, DT, track);

    // First move forward to establish measurable progress.
    Vector2 forwardPosition = Interpolate(
        points[0], points[1], 0.5f
    );

    tracker.Update(
        forwardPosition, heading, SPEED, DT, track
    );

    float forwardProgress = tracker.GetProgress();

    assert(forwardProgress > 0.0f);

    // Now travel backwards along the same segment.
    for (int i = 9; i >= 0; i--) {

        float t = static_cast<float>(i) / 20.0f;

        Vector2 position = Interpolate(
            points[0], points[1], t
        );

        tracker.Update(
            position,
            heading,
            -SPEED,
            DT,
            track
        );
    }

    assert(tracker.GetProgress() < forwardProgress);

    std::cout << "Continuous reverse progress test passed\n";
}

// =====================================
// TEST 3: LAP COMPLETION
// =====================================

void TestLapCompletion() {

    Track track(12345);
    ProgressTracker tracker;

    const auto& points = track.GetCenterline();

    constexpr float SPEED = 100.0f;
    constexpr float STEP_DISTANCE = 5.0f;
    constexpr float DT = STEP_DISTANCE / SPEED;

    // Initialise at the starting position.
    float initialHeading =
        GetSegmentHeading(points[0], points[1]);

    tracker.Update(
        points[0],
        initialHeading,
        0.0f,
        DT,
        track
    );

    // Traverse the complete closed centreline.
    for (std::size_t i = 0; i < points.size(); i++) {

        Vector2 a = points[i];
        Vector2 b = points[(i + 1) % points.size()];

        float dx = b.x - a.x;
        float dy = b.y - a.y;

        float segmentLength = sqrtf(dx * dx + dy * dy);

        int steps = static_cast<int>(
            ceilf(segmentLength / STEP_DISTANCE)
        );

        float heading = GetSegmentHeading(a, b);

        for (int j = 1; j <= steps; j++) {

            float t = static_cast<float>(j) / steps;

            Vector2 position = Interpolate(a, b, t);

            tracker.Update(
                position,
                heading,
                SPEED,
                DT,
                track
            );
        }
    }

    assert(tracker.IsLapCompleted());

    std::cout << "Continuous lap completion test passed\n";
}
// =====================================
// TEST 4: WRONG-WAY DETECTION
// =====================================

void TestWrongWayDetection() {

    Track track(12345);
    ProgressTracker tracker;

    const auto& points = track.GetCenterline();

    constexpr float SPEED = 100.0f;
    constexpr float STEP_DISTANCE = 5.0f;
    constexpr float DT = STEP_DISTANCE / SPEED;

    // Start at the beginning of the first segment.
    float heading = GetSegmentHeading(points[0], points[1]);

    tracker.Update(
        points[0], heading, 0.0f, DT, track
    );

    // Move backwards around the track.
    for (int i = 0; i < 30; i++) {

        float t = static_cast<float>(i + 1) / 30.0f;

        // Move from points[0] towards the previous centreline point.
        Vector2 position = Interpolate(
            points[0],
            points.back(),
            t
        );

        tracker.Update(
            position,
            heading,
            -SPEED,
            DT,
            track
        );
    }

    assert(tracker.IsWrongWay());

    std::cout << "Continuous wrong-way detection test passed\n";
}

// =====================================
// TEST 5: STALL DETECTION
// =====================================

void TestStallDetection() {

    Track track(12345);
    ProgressTracker tracker;

    const auto& points = track.GetCenterline();

    float heading = GetSegmentHeading(points[0], points[1]);

    constexpr float DT = 0.016f;

    tracker.Update(points[0], heading, 0.0f, DT, track);

    // Phase 1: Stationary
    for (int i = 0; i < 250; i++) {
        tracker.Update(points[0], heading, 0.0f, DT, track);
    }

    std::cout << "\nAfter stationary period:\n";
    std::cout << "Stalled: " << tracker.IsStalled() << '\n';
    std::cout << "Progress: " << tracker.GetProgress() << '\n';
// Phase 2: Resume movement at a consistent speed.
    constexpr float SPEED = 100.0f;
    constexpr int STEPS = 10;

    float dx = points[1].x - points[0].x;
    float dy = points[1].y - points[0].y;

    float segmentLength = sqrtf(dx * dx + dy * dy);

    // Time required to travel the segment at SPEED.
    float movementTime = segmentLength / SPEED;
    float stepDT = movementTime / STEPS;

    for (int i = 1; i <= STEPS; i++) {

        float t = static_cast<float>(i) / STEPS;

        Vector2 position = Interpolate(
            points[0],
            points[1],
            t
        );

        tracker.Update(
            position,
            heading,
            SPEED,
            stepDT,
            track
        );
    }

    std::cout << "\nAfter movement resumes:\n";
    std::cout << "Stalled: " << tracker.IsStalled() << '\n';
    std::cout << "Progress: " << tracker.GetProgress() << '\n';

    assert(!tracker.IsStalled());

    std::cout << "Stall detection and recovery test passed\n";
}
void TestTrackingStability() {

    Track track(12345);
    ProgressTracker tracker;

    const auto& points = track.GetCenterline();

    constexpr float SPEED = 100.0f;
    constexpr float STEP_DISTANCE = 5.0f;
    constexpr float DT = STEP_DISTANCE / SPEED;

    float heading = GetSegmentHeading(points[0], points[1]);

    tracker.Update(points[0], heading, 0.0f, DT, track);

    float previousProgress = tracker.GetProgress();

    float maximumJump = 0.0f;

    for (std::size_t i = 0; i < points.size(); i++) {

        Vector2 a = points[i];
        Vector2 b = points[(i + 1) % points.size()];

        float dx = b.x - a.x;
        float dy = b.y - a.y;

        float segmentLength = sqrtf(dx * dx + dy * dy);

        int steps = static_cast<int>(
            ceilf(segmentLength / STEP_DISTANCE)
        );

        float currentHeading = GetSegmentHeading(a, b);

        for (int j = 1; j <= steps; j++) {

            float t = static_cast<float>(j) / steps;

            Vector2 position = Interpolate(a, b, t);

            tracker.Update(
                position,
                currentHeading,
                SPEED,
                DT,
                track
            );

            float currentProgress = tracker.GetProgress();

            float jump = currentProgress - previousProgress;

            assert(jump >= -0.01f);

            maximumJump = std::max(maximumJump, jump);

            previousProgress = currentProgress;
        }
    }

    std::cout << "Maximum progress jump: "
              << maximumJump << " pixels\n";

    assert(maximumJump < 15.0f);

    std::cout << "Tracking stability test passed\n";
}
void TestFalseLapDetection() {

    Track track(12345);
    ProgressTracker tracker;

    const auto& points = track.GetCenterline();

    constexpr float SPEED = 100.0f;
    constexpr float STEP_DISTANCE = 5.0f;
    constexpr float DT = STEP_DISTANCE / SPEED;

    // Initialise at the starting position.
    float heading = GetSegmentHeading(points[0], points[1]);

    tracker.Update(
        points[0], heading, 0.0f, DT, track
    );

    // Move backwards around the entire centreline.
    for (std::size_t i = 0; i < points.size(); i++) {

        Vector2 a = points[(points.size() - i) % points.size()];
        Vector2 b = points[(points.size() - i - 1 + points.size())
                           % points.size()];

        float dx = b.x - a.x;
        float dy = b.y - a.y;

        float segmentLength = sqrtf(dx * dx + dy * dy);

        int steps = static_cast<int>(
            ceilf(segmentLength / STEP_DISTANCE)
        );

        float reverseHeading = GetSegmentHeading(a, b);

        for (int j = 1; j <= steps; j++) {

            float t = static_cast<float>(j) / steps;

            Vector2 position = Interpolate(a, b, t);

            // Vehicle faces forward but travels backwards.
            tracker.Update(
                position,
                reverseHeading + PI,
                -SPEED,
                DT,
                track
            );
        }
    }

    assert(!tracker.IsLapCompleted());

    std::cout << "False lap detection test passed\n";
}
void TestProjectionAmbiguity() {

    Track track(12345);

    const auto& points = track.GetCenterline();

    constexpr float MIN_DISTANCE = 50.0f;

    bool foundCloseSegments = false;

    for (std::size_t i = 0; i < points.size(); i++) {

        for (std::size_t j = i + 6; j < points.size(); j++) {

            float dx = points[i].x - points[j].x;
            float dy = points[i].y - points[j].y;

            float distance = sqrtf(dx * dx + dy * dy);

            if (distance < MIN_DISTANCE) {

                std::cout
                    << "Nearby segments found: "
                    << i << " and " << j
                    << ", distance: " << distance
                    << " pixels\n";

                foundCloseSegments = true;
                break;
            }
        }

        if (foundCloseSegments) {
            break;
        }
    }

    assert(foundCloseSegments);

    std::cout << "Projection ambiguity geometry test passed\n";
}
void TestProjectionTracking() {

    Track track(12345);
    ProgressTracker tracker;

    const auto& points = track.GetCenterline();

    constexpr float SPEED = 100.0f;
    constexpr float STEP_DISTANCE = 5.0f;

    float dt = STEP_DISTANCE / SPEED;

    tracker.Update(
        points[0],
        GetSegmentHeading(points[0], points[1]),
        0.0f,
        dt,
        track
    );

    float expectedProgress = 0.0f;

    for (std::size_t i = 0; i < 6; i++) {

        Vector2 a = points[i];
        Vector2 b = points[i + 1];

        float dx = b.x - a.x;
        float dy = b.y - a.y;

        float length = sqrtf(dx * dx + dy * dy);

        int steps = static_cast<int>(
            ceilf(length / STEP_DISTANCE)
        );

        float heading = GetSegmentHeading(a, b);

        for (int j = 1; j <= steps; j++) {

            float t = static_cast<float>(j) / steps;

            Vector2 position = Interpolate(a, b, t);

            tracker.Update(
                position,
                heading,
                SPEED,
                dt,
                track
            );
        }

        expectedProgress += length;
    }

    float actualProgress = tracker.GetProgress();

    std::cout << "Expected progress: "
              << expectedProgress << '\n';

    std::cout << "Actual progress: "
              << actualProgress << '\n';

    assert(std::abs(actualProgress - expectedProgress) < 2.0f);

    std::cout << "Projection tracking test passed\n";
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
    TestTrackingStability();
    TestFalseLapDetection();
    TestProjectionAmbiguity();
    TestProjectionTracking();
    std::cout << "\nAll ProgressTracker tests passed!\n";

    return 0;
}