#include "ProgressTracker.h"

#include <cmath>
#include <limits>
#include <algorithm>

ProgressTracker::ProgressTracker()
    : trackLength(0.0f),
      previousTrackDistance(0.0f),
      totalProgress(0.0f),
      initialized(false),
      lapCompleted(false),
      wrongWayTime(0.0f),
      wrongWay(false),
      stallTime(0.0f),
      stalled(false) {
}

void ProgressTracker::Reset() {

    trackLength = 0.0f;
    cumulativeDistances.clear();

    previousTrackDistance = 0.0f;
    totalProgress = 0.0f;

    initialized = false;
    lapCompleted = false;

    wrongWayTime = 0.0f;
    wrongWay = false;

    stallTime = 0.0f;
    stalled = false;
}

void ProgressTracker::BuildTrackDistances(
    const std::vector<Vector2>& centerline
) {

    cumulativeDistances.clear();

    const std::size_t count = centerline.size();

    cumulativeDistances.resize(count + 1, 0.0f);

    trackLength = 0.0f;

    for (std::size_t i = 0; i < count; i++) {

        Vector2 a = centerline[i];
        Vector2 b = centerline[(i + 1) % count];

        float dx = b.x - a.x;
        float dy = b.y - a.y;

        float segmentLength = std::sqrt(dx * dx + dy * dy);

        trackLength += segmentLength;

        cumulativeDistances[i + 1] = trackLength;
    }
}

ProgressTracker::Projection ProgressTracker::ProjectOntoSegment(
    Vector2 position,
    const std::vector<Vector2>& centerline,
    std::size_t segmentIndex
) const {

    const std::size_t count = centerline.size();

    Vector2 a = centerline[segmentIndex];
    Vector2 b = centerline[(segmentIndex + 1) % count];

    float dx = b.x - a.x;
    float dy = b.y - a.y;

    float segmentLengthSquared = dx * dx + dy * dy;

    float t = 0.0f;

    if (segmentLengthSquared > 0.000001f) {

        t = (
            (position.x - a.x) * dx +
            (position.y - a.y) * dy
        ) / segmentLengthSquared;

        t = std::clamp(t, 0.0f, 1.0f);
    }

    Vector2 closestPoint = {
        a.x + t * dx,
        a.y + t * dy
    };

    float errorX = position.x - closestPoint.x;
    float errorY = position.y - closestPoint.y;

    float distanceSquared =
        errorX * errorX + errorY * errorY;

    float segmentLength = std::sqrt(segmentLengthSquared);

    Vector2 tangent = { 0.0f, 0.0f };

    if (segmentLength > 0.000001f) {

        tangent.x = dx / segmentLength;
        tangent.y = dy / segmentLength;
    }

    Projection result;

    result.segmentIndex = segmentIndex;
    result.t = t;

    result.distanceAlongTrack =
        cumulativeDistances[segmentIndex] +
        t * segmentLength;

    result.distanceSquared = distanceSquared;
    result.tangent = tangent;

    return result;
}

ProgressTracker::Projection ProgressTracker::FindClosestProjection(
    Vector2 position,
    const std::vector<Vector2>& centerline,
    bool searchAll
) const {

    const std::size_t count = centerline.size();

    Projection bestProjection{};
    bestProjection.distanceSquared =
        std::numeric_limits<float>::max();

    if (searchAll) {

        for (std::size_t i = 0; i < count; i++) {

            Projection candidate =
                ProjectOntoSegment(position, centerline, i);

            if (candidate.distanceSquared <
                bestProjection.distanceSquared) {

                bestProjection = candidate;
            }
        }
    }
    else {

        int previousSegment =
            static_cast<int>(bestProjection.segmentIndex);

        // The previous projection determines the local search centre.
        // It is stored in previousTrackDistance, so locate its segment.
        auto it = std::upper_bound(
            cumulativeDistances.begin(),
            cumulativeDistances.end(),
            previousTrackDistance
        );

        previousSegment = static_cast<int>(
            std::distance(cumulativeDistances.begin(), it) - 1
        );

        previousSegment =
            (previousSegment + static_cast<int>(count)) %
            static_cast<int>(count);

        for (int offset = -SEARCH_WINDOW;
             offset <= SEARCH_WINDOW;
             offset++) {

            int index = previousSegment + offset;

            index %= static_cast<int>(count);

            if (index < 0) {
                index += static_cast<int>(count);
            }

            Projection candidate =
                ProjectOntoSegment(
                    position,
                    centerline,
                    static_cast<std::size_t>(index)
                );

            if (candidate.distanceSquared <
                bestProjection.distanceSquared) {

                bestProjection = candidate;
            }
        }
    }

    return bestProjection;
}

void ProgressTracker::Update(
    Vector2 position,
    float heading,
    float speed,
    float dt,
    const Track& track
) {

    if (dt <= 0.0f || lapCompleted) {
        return;
    }

    const std::vector<Vector2>& centerline =
        track.GetCenterline();

    if (centerline.size() < 3) {
        return;
    }

    // Initialise track distances once
    if (cumulativeDistances.empty()) {

        BuildTrackDistances(centerline);
    }

    if (trackLength <= 0.0f) {
        return;
    }

    // First update establishes the initial position
    if (!initialized) {

        Projection initialProjection =
            FindClosestProjection(position, centerline, true);

        previousTrackDistance =
            initialProjection.distanceAlongTrack;

        initialized = true;

        return;
    }

    // Find the nearest projection in a small local window
    Projection currentProjection =
        FindClosestProjection(position, centerline, false);

    float currentDistance =
        currentProjection.distanceAlongTrack;

    // Calculate signed distance change
    float delta = currentDistance - previousTrackDistance;

    // Handle crossing the closing segment of the track
    if (delta > trackLength * 0.5f) {
        delta -= trackLength;
    }
    else if (delta < -trackLength * 0.5f) {
        delta += trackLength;
    }

    // Signed progress: forward adds, backward subtracts
    totalProgress += delta;

    previousTrackDistance = currentDistance;

    // Detect completed forward lap
    if (totalProgress >= trackLength) {

        lapCompleted = true;
        return;
    }

    // Calculate actual movement along the track tangent
    Vector2 forward = {
        std::cos(heading),
        std::sin(heading)
    };

    float alongTrackSpeed = speed * (
        forward.x * currentProjection.tangent.x +
        forward.y * currentProjection.tangent.y
    );

    // Wrong-way detection
    if (alongTrackSpeed < -MIN_WRONG_WAY_SPEED) {

        wrongWayTime += dt;
    }
    else {

        wrongWayTime = 0.0f;
    }

    wrongWay = wrongWayTime > WRONG_WAY_DURATION;

    // Stall detection
    if (delta <= MIN_PROGRESS_PER_FRAME) {

        stallTime += dt;
    }
    else {

        stallTime = 0.0f;
    }

    stalled = stallTime > STALL_DURATION;
}

float ProgressTracker::GetProgress() const {
    return totalProgress;
}

float ProgressTracker::GetTrackLength() const {
    return trackLength;
}

bool ProgressTracker::IsLapCompleted() const {
    return lapCompleted;
}

bool ProgressTracker::IsWrongWay() const {
    return wrongWay;
}

bool ProgressTracker::IsStalled() const {
    return stalled;
}