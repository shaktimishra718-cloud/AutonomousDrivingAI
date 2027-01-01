#pragma once

#include "raylib.h"
#include <vector>
#include <cstdint>

class Track {

private:

    // Centre of the simulation window
    Vector2 center;

    // Points used to construct the track
    std::vector<Vector2> controlPoints;

    // Smooth path passing through control points
    std::vector<Vector2> centerline;

    // Road boundaries
    std::vector<Vector2> outerBoundary;
    std::vector<Vector2> innerBoundary;

    // Seed for reproducible random generation
    std::uint32_t seed;

    // Track generation functions
    void generateControlPoints();
    void generateCenterline();
    void generateBoundaries();
    bool isInsideWindow() const;
    bool isRoadWidthValid() const;
    bool doIntersect(Vector2 a, Vector2 b, Vector2 c, Vector2 d) const;
    bool hasSelfIntersections(const std::vector<Vector2>& boundary) const;
    bool isPointInsidePolygon(Vector2 point, const std::vector<Vector2>& polygon) const;

public:

    // Constructor
    explicit Track(std::uint32_t seed);

    bool IsValid() const;
    bool IsOnRoad(Vector2 point) const;

    float GetRayDistance(
        Vector2 origin,
        Vector2 direction,
        float maxRange
    ) const;

    // Render the track
    void Draw() const;

    // Starting position
    Vector2 GetStartPosition() const;

    // Read-only access to the centreline
    const std::vector<Vector2>& GetCenterline() const;
};