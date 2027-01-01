
#pragma once

#include "raylib.h"
#include "Track.h"
#include "Sensor.h"

#include <array>

class Vehicle {

private:

    // Position and orientation
    Vector2 position;
    float heading;

    // Movement
    float speed;
    float steeringAngle;

    // Physical properties
    float wheelBase;
    float maxSpeed;
    float acceleration;
    float friction;
    float maxSteeringAngle;
    float throttle;
    float brake;
    float reverse;

    // Five distance sensors
    std::array<Sensor, 5> sensors;

    // Relative sensor angles (in radians)
    const std::array<float, 5> sensorAngles = {
        -1.5707963f,  // -90 degrees: Left
        -0.7853982f,  // -45 degrees: Front-left
         0.0f,        //   0 degrees: Front
         0.7853982f,  // +45 degrees: Front-right
         1.5707963f   // +90 degrees: Right
    };

    // Maximum sensor detection range
    static constexpr float SENSOR_RANGE = 150.0f;

public:

    // Constructor
    Vehicle(Vector2 startPosition);

    // Update vehicle physics and sensors
    void Update(float dt, const Track& track);

    // Render vehicle and sensors
    void Draw() const;

    // Control functions
    void SetSteering(float value);
    void SetThrottle(float value);
    void SetBrake(float value);
    void SetReverse(float value);
};
