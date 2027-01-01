
#include "Vehicle.h"

#include <algorithm>
#include <cmath>

// Constructor
Vehicle::Vehicle(Vector2 startPosition)
    : sensors{
        Sensor(SENSOR_RANGE),
        Sensor(SENSOR_RANGE),
        Sensor(SENSOR_RANGE),
        Sensor(SENSOR_RANGE),
        Sensor(SENSOR_RANGE)
    }
{
    position = startPosition;

    heading = 0.0f;

    speed = 0.0f;
    steeringAngle = 0.0f;

    wheelBase = 40.0f;
    maxSpeed = 300.0f;

    acceleration = 150.0f;
    friction = 50.0f;

    maxSteeringAngle = 30.0f * (PI / 180.0f);

    throttle = 0.0f;
    brake = 0.0f;
    reverse = 0.0f;
}

// Update vehicle physics and sensors
void Vehicle::Update(float dt, const Track& track) {

    // Forward acceleration
    speed += throttle * acceleration * dt;

    // Reverse acceleration
    speed -= reverse * acceleration * dt;

    // Braking
    if (brake > 0.0f) {

        if (speed > 0.0f) {
            speed = std::max(0.0f, speed - acceleration * 2.0f * dt);
        }
        else if (speed < 0.0f) {
            speed = std::min(0.0f, speed + acceleration * 2.0f * dt);
        }
    }

    // Natural friction
    if (throttle == 0.0f && reverse == 0.0f && brake == 0.0f) {

        if (speed > 0.0f) {
            speed = std::max(0.0f, speed - friction * dt);
        }
        else if (speed < 0.0f) {
            speed = std::min(0.0f, speed + friction * dt);
        }
    }

    // Speed limits
    speed = std::clamp(speed, -maxSpeed * 0.5f, maxSpeed);

    Vector2 previousPosition = position;

    // Update position
    position.x += speed * cosf(heading) * dt;
    position.y += speed * sinf(heading) * dt;

    // Track collision detection
    if (!track.IsOnRoad(position)) {
        position = previousPosition;
        speed = 0.0f;
    }

    // Screen boundary protection
    constexpr float margin = 30.0f;

    if (position.x < margin || position.x > 1280.0f - margin ||
        position.y < margin || position.y > 800.0f - margin) {

        position.x = std::clamp(position.x, margin, 1280.0f - margin);
        position.y = std::clamp(position.y, margin, 800.0f - margin);

        speed = 0.0f;
    }

    // Update vehicle heading
    heading += (speed / wheelBase) * tanf(steeringAngle) * dt;

    // Update all five sensors
    for (int i = 0; i < 5; i++) {

        float sensorAngle = heading + sensorAngles[i];

        sensors[i].Update(position, sensorAngle, track);
    }
}

// Steering control
void Vehicle::SetSteering(float value) {
    steeringAngle = std::clamp(value, -1.0f, 1.0f) * maxSteeringAngle;
}

// Throttle control
void Vehicle::SetThrottle(float value) {
    throttle = std::clamp(value, 0.0f, 1.0f);
}

// Brake control
void Vehicle::SetBrake(float value) {
    brake = std::clamp(value, 0.0f, 1.0f);
}

// Reverse control
void Vehicle::SetReverse(float value) {
    reverse = std::clamp(value, 0.0f, 1.0f);
}

// Draw vehicle and sensors


void Vehicle::Draw() const {

    // Draw sensor rays
    for (const Sensor& sensor : sensors) {
        sensor.Draw();
    }

    // Sensor readings panel - top right
    int panelX = 1000;
    int panelY = 20;

    DrawRectangle(panelX - 15, panelY - 10, 220, 155, DARKGRAY);

    DrawText("SENSOR READINGS", panelX, panelY, 18, YELLOW);

    for (int i = 0; i < 5; i++) {
        DrawText(
            TextFormat("Sensor %d: %.2f", i + 1,
                       sensors[i].GetNormalizedDistance()),
            panelX,
            panelY + 28 + i * 23,
            18,
            WHITE
        );
    }

    // Vehicle dimensions
    float width = 50.0f;
    float height = 25.0f;

    Rectangle car = {
        position.x - width / 2.0f,
        position.y - height / 2.0f,
        width,
        height
    };

    Vector2 origin = {
        width / 2.0f,
        height / 2.0f
    };

    // Draw rotated vehicle
    DrawRectanglePro(
        car,
        origin,
        heading * RAD2DEG,
        BLUE
    );

    // Mark vehicle front
    DrawCircleV(
        {
            position.x + cosf(heading) * 15.0f,
            position.y + sinf(heading) * 15.0f
        },
        4.0f,
        YELLOW
    );
}


