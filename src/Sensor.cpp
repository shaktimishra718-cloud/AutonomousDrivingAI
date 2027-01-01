
#include "Sensor.h"
#include "Track.h"

#include <cmath>

// Constructor
Sensor::Sensor(float range)
    : origin{0.0f, 0.0f},
      direction{0.0f, 0.0f},
      maxRange(range),
      distance(range),
      hitPoint{0.0f, 0.0f},
      hit(false) {
}

// Update sensor
void Sensor::Update(Vector2 start, float angle, const Track& track) {

    // Set sensor origin
    origin = start;

    // Calculate direction using angle in radians
    direction = {
        cosf(angle),
        sinf(angle)
    };

    // Detect nearest road boundary
    distance = track.GetRayDistance(
        origin,
        direction,
        maxRange
    );

    // Check whether a boundary was detected
    hit = distance < maxRange;

    // Calculate intersection point
    hitPoint = {
        origin.x + direction.x * distance,
        origin.y + direction.y * distance
    };
}

// Draw sensor ray
void Sensor::Draw() const {

    Color rayColor = hit ? RED : GREEN;

    DrawLineEx(
        origin,
        hitPoint,
        2.0f,
        rayColor
    );

    if (hit) {
        DrawCircleV(hitPoint, 4.0f, YELLOW);
    }
}

// Return measured distance
float Sensor::GetDistance() const {
    return distance;
}
float Sensor::GetNormalizedDistance() const {
    return distance / maxRange;
}

// Return hit status
bool Sensor::HasHit() const {
    return hit;
}
