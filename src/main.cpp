#include "raylib.h"
#include "Track.h"
#include "Vehicle.h"

int main() {

    // Initialize simulator
    InitWindow(1280, 800, "Autonomous Driving AI");
    SetTargetFPS(60);

    // Generate track using a fixed seed
    Track track(12345);
    Vehicle car(track.GetStartPosition());
    //collision detection
    Vector2 start = track.GetStartPosition();

    TraceLog(LOG_INFO, "Start position: %.2f, %.2f",
            start.x, start.y);

    TraceLog(LOG_INFO, "Is on road: %s",
            track.IsOnRoad(start) ? "YES" : "NO");

    // Main simulator loop
    while (!WindowShouldClose()) {

        // Keyboard controls
        car.SetThrottle(IsKeyDown(KEY_W) ? 1.0f : 0.0f);
        car.SetReverse(IsKeyDown(KEY_S) ? 1.0f : 0.0f);
        car.SetBrake(IsKeyDown(KEY_SPACE) ? 1.0f : 0.0f);

        float steering = 0.0f;

        if (IsKeyDown(KEY_A)) steering = -1.0f;
        if (IsKeyDown(KEY_D)) steering = 1.0f;

        car.SetSteering(steering);

        // Update vehicle physics
        float dt = GetFrameTime();
        car.Update(dt, track);

        // Rendering
        BeginDrawing();
        ClearBackground({35, 38, 42, 255});

        track.Draw();
        car.Draw();

        DrawText("AUTONOMOUS DRIVING SIMULATOR", 20, 20, 25, WHITE);
        DrawText("Environment: READY", 20, 60, 18, GREEN);
        DrawText("W: Accelerate | S: Brake | A/D: Steer", 20, 90, 18, YELLOW);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
