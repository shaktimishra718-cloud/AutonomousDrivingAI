
#pragma once

#include "raylib.h"
class Track;
class Sensor {

private:

    // Starting point of the sensor ray
    Vector2 origin;

    // Direction in which the sensor points
    Vector2 direction;

    // Maximum detection distance
    float maxRange;

    // Actual measured distance
    float distance;

    // Point where the ray hits an obstacle
    Vector2 hitPoint;

    // Whether the ray detected a boundary
    bool hit;

public:

    // Constructor
    Sensor(float range);

    // Cast the sensor ray
   void Update(Vector2 start, float angle, const Track& track);

    // Render the sensor ray
    void Draw() const;

    // Get measured distance
    float GetDistance() const;

    float GetNormalizedDistance() const;

    // Check whether an obstacle was detected
    bool HasHit() const;
};
