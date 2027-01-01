
#include "Track.h"

#include <algorithm>
#include <cmath>
#include <random>

// 2D cross product
float cross(Vector2 a, Vector2 b) {
    return a.x * b.y - a.y * b.x;
}

// Constants
constexpr float PI_VALUE = 3.14159265f;
constexpr int NUM_CONTROL_POINTS = 12;
constexpr int SAMPLES_PER_SEGMENT = 20;

// Helper function: determine orientation of three points
int orientation(Vector2 a, Vector2 b, Vector2 c) {

    float cross =
        (b.x - a.x) * (c.y - a.y) -
        (b.y - a.y) * (c.x - a.x);

    if (cross > 0.001f) return 1;
    if (cross < -0.001f) return -1;

    return 0;
}

// Helper function: check whether point p lies on segment ab
bool onSegment(Vector2 a, Vector2 b, Vector2 p) {

    return p.x <= std::max(a.x, b.x) + 0.001f &&
           p.x >= std::min(a.x, b.x) - 0.001f &&
           p.y <= std::max(a.y, b.y) + 0.001f &&
           p.y >= std::min(a.y, b.y) - 0.001f;
}


// Constructor
Track::Track(std::uint32_t seed) {

    center = {640.0f, 400.0f};

    constexpr int MAX_ATTEMPTS = 100;

    for (int attempt = 0; attempt < MAX_ATTEMPTS; attempt++) {

        this->seed = seed + attempt;

        generateControlPoints();
        generateCenterline();
        generateBoundaries();

        bool valid =
            isInsideWindow() &&
            isRoadWidthValid() &&
            !hasSelfIntersections(outerBoundary) &&
            !hasSelfIntersections(innerBoundary);
        

       if (valid) {
            TraceLog(
                LOG_INFO,
                "Valid track generated. Seed: %u, Attempt: %d",
                this->seed,
                attempt + 1
            );

            return;
        } 
    }

    // Clear invalid geometry if all attempts fail
    controlPoints.clear();
    centerline.clear();
    outerBoundary.clear();
    innerBoundary.clear();

    TraceLog(
        LOG_ERROR,
        "Unable to generate a valid track after 100 attempts"
    );
}


// Generate random control points
void Track::generateControlPoints() {

    controlPoints.clear();

    std::mt19937 rng(seed);

    std::uniform_real_distribution<float> variation(0.85f, 1.15f);

    const float radiusX = 350.0f;
    const float radiusY = 250.0f;

    for (int i = 0; i < NUM_CONTROL_POINTS; i++) {

        float angle =
            2.0f * PI_VALUE * i / NUM_CONTROL_POINTS;

        float scale = variation(rng);

        float x = center.x + radiusX * scale * cosf(angle);
        float y = center.y + radiusY * scale * sinf(angle);

        controlPoints.push_back({x, y});
    }
}


// Generate smooth centreline using Catmull-Rom spline
void Track::generateCenterline() {

    centerline.clear();

    int n = static_cast<int>(controlPoints.size());

    if (n < 4) {
        return;
    }

    for (int i = 0; i < n; i++) {

        Vector2 p0 = controlPoints[(i - 1 + n) % n];
        Vector2 p1 = controlPoints[i];
        Vector2 p2 = controlPoints[(i + 1) % n];
        Vector2 p3 = controlPoints[(i + 2) % n];

        for (int j = 0; j < SAMPLES_PER_SEGMENT; j++) {

            float t = static_cast<float>(j) / SAMPLES_PER_SEGMENT;
            float t2 = t * t;
            float t3 = t2 * t;

            float x = 0.5f * (
                2.0f * p1.x +
                (-p0.x + p2.x) * t +
                (2.0f * p0.x - 5.0f * p1.x +
                 4.0f * p2.x - p3.x) * t2 +
                (-p0.x + 3.0f * p1.x -
                 3.0f * p2.x + p3.x) * t3
            );

            float y = 0.5f * (
                2.0f * p1.y +
                (-p0.y + p2.y) * t +
                (2.0f * p0.y - 5.0f * p1.y +
                 4.0f * p2.y - p3.y) * t2 +
                (-p0.y + 3.0f * p1.y -
                 3.0f * p2.y + p3.y) * t3
            );

            centerline.push_back({x, y});
        }
    }
}


// Generate inner and outer road boundaries
void Track::generateBoundaries() {

    outerBoundary.clear();
    innerBoundary.clear();

    const float halfWidth = 45.0f;

    int n = static_cast<int>(centerline.size());

    if (n < 3) {
        return;
    }

    for (int i = 0; i < n; i++) {

        Vector2 previous = centerline[(i - 1 + n) % n];
        Vector2 next = centerline[(i + 1) % n];

        float dx = next.x - previous.x;
        float dy = next.y - previous.y;

        float length = sqrtf(dx * dx + dy * dy);

        if (length < 0.001f) {

            outerBoundary.clear();
            innerBoundary.clear();

            return;
        }

        dx /= length;
        dy /= length;

        Vector2 normal = {-dy, dx};

        innerBoundary.push_back({
            centerline[i].x + normal.x * halfWidth,
            centerline[i].y + normal.y * halfWidth
        });

        outerBoundary.push_back({
            centerline[i].x - normal.x * halfWidth,
            centerline[i].y - normal.y * halfWidth
        });
    }
}


// Validate whether the complete track fits inside the window
bool Track::isInsideWindow() const {

    const float margin = 20.0f;

    const float screenWidth = 1280.0f;
    const float screenHeight = 800.0f;

    if (centerline.size() < 3 ||
        outerBoundary.size() != centerline.size() ||
        innerBoundary.size() != centerline.size()) {

        return false;
    }

    for (const Vector2& point : outerBoundary) {

        if (point.x < margin ||
            point.x > screenWidth - margin ||
            point.y < margin ||
            point.y > screenHeight - margin) {

            return false;
        }
    }

    for (const Vector2& point : innerBoundary) {

        if (point.x < margin ||
            point.x > screenWidth - margin ||
            point.y < margin ||
            point.y > screenHeight - margin) {

            return false;
        }
    }

    return true;
}

bool Track::isRoadWidthValid() const {

    const float MIN_WIDTH = 70.0f;
    const float MAX_WIDTH = 110.0f;

    if (innerBoundary.size() != outerBoundary.size() ||
        innerBoundary.empty()) {
        return false;
    }

    for (size_t i = 0; i < innerBoundary.size(); i++) {

        float dx = outerBoundary[i].x - innerBoundary[i].x;
        float dy = outerBoundary[i].y - innerBoundary[i].y;

        float width = sqrtf(dx * dx + dy * dy);

        if (width < MIN_WIDTH || width > MAX_WIDTH) {
            return false;
        }
    }

    return true;
}


// Check whether two line segments intersect
bool Track::doIntersect(
    Vector2 a, Vector2 b,
    Vector2 c, Vector2 d
) const {

    int o1 = orientation(a, b, c);
    int o2 = orientation(a, b, d);
    int o3 = orientation(c, d, a);
    int o4 = orientation(c, d, b);

    // General intersection
    if (o1 * o2 < 0 && o3 * o4 < 0) {
        return true;
    }

    // Collinear cases
    if (o1 == 0 && onSegment(a, b, c)) return true;
    if (o2 == 0 && onSegment(a, b, d)) return true;
    if (o3 == 0 && onSegment(c, d, a)) return true;
    if (o4 == 0 && onSegment(c, d, b)) return true;

    return false;
}


// Check whether a boundary intersects itself
bool Track::hasSelfIntersections(
    const std::vector<Vector2>& boundary
) const {

    int n = static_cast<int>(boundary.size());

    if (n < 3) {
        return true;
    }

    for (int i = 0; i < n; i++) {

        Vector2 a = boundary[i];
        Vector2 b = boundary[(i + 1) % n];

        for (int j = i + 1; j < n; j++) {

            // Skip adjacent segments
            if (j == i + 1) {
                continue;
            }

            // Skip first and last segments
            if (i == 0 && j == n - 1) {
                continue;
            }

            Vector2 c = boundary[j];
            Vector2 d = boundary[(j + 1) % n];

            if (doIntersect(a, b, c, d)) {
                return true;
            }
        }
    }

    return false;
}


// Draw the generated track
void Track::Draw() const {

    if (centerline.size() < 3 ||
        outerBoundary.size() != centerline.size() ||
        innerBoundary.size() != centerline.size()) {

        return;
    }

    // Prepare vertices for continuous road rendering
    std::vector<Vector2> roadVertices;

    roadVertices.reserve(2 * outerBoundary.size() + 2);

    for (size_t i = 0; i < outerBoundary.size(); i++) {

        roadVertices.push_back(outerBoundary[i]);
        roadVertices.push_back(innerBoundary[i]);
    }

    // Close the road surface
    roadVertices.push_back(outerBoundary[0]);
    roadVertices.push_back(innerBoundary[0]);

    DrawTriangleStrip(
        roadVertices.data(),
        static_cast<int>(roadVertices.size()),
        DARKGRAY
    );

    // Draw outer boundary
    for (size_t i = 0; i < outerBoundary.size(); i++) {

        size_t next = (i + 1) % outerBoundary.size();

        DrawLineEx(
            outerBoundary[i],
            outerBoundary[next],
            4.0f,
            WHITE
        );
    }

    // Draw inner boundary
    for (size_t i = 0; i < innerBoundary.size(); i++) {

        size_t next = (i + 1) % innerBoundary.size();

        DrawLineEx(
            innerBoundary[i],
            innerBoundary[next],
            4.0f,
            WHITE
        );
    }

    // Draw starting line
    Vector2 start = centerline[0];
    Vector2 next = centerline[1];

    float dx = next.x - start.x;
    float dy = next.y - start.y;

    float length = sqrtf(dx * dx + dy * dy);

    if (length > 0.001f) {

        Vector2 normal = {-dy / length, dx / length};

        DrawLineEx(
            {
                start.x - normal.x * 45.0f,
                start.y - normal.y * 45.0f
            },
            {
                start.x + normal.x * 45.0f,
                start.y + normal.y * 45.0f
            },
            4.0f,
            RED
        );
    }
}
bool Track::IsValid() const {
    return centerline.size() >= 3 &&
           outerBoundary.size() == centerline.size() &&
           innerBoundary.size() == centerline.size();
}
bool Track::isPointInsidePolygon(
    Vector2 point,
    const std::vector<Vector2>& polygon
) const {

    bool inside = false;

    int n = static_cast<int>(polygon.size());

    for (int i = 0, j = n - 1; i < n; j = i++) {

        Vector2 a = polygon[i];
        Vector2 b = polygon[j];

        bool intersects =
            ((a.y > point.y) != (b.y > point.y)) &&
            (point.x < (b.x - a.x) *
            (point.y - a.y) / (b.y - a.y) + a.x);

        if (intersects) {
            inside = !inside;
        }
    }

    return inside;
}
bool Track::IsOnRoad(Vector2 point) const {

    bool insideOuter =
        isPointInsidePolygon(point, outerBoundary);

    bool insideInner =
        isPointInsidePolygon(point, innerBoundary);

    TraceLog(LOG_INFO, "Inside outer: %s | Inside inner: %s",
        insideOuter ? "YES" : "NO",
        insideInner ? "YES" : "NO");

    return insideOuter && !insideInner;
}

//Sensor Part
float Track::GetRayDistance(
    Vector2 origin,
    Vector2 direction,
    float maxRange
) const {

    float nearestDistance = maxRange;

    // Check both road boundaries
    const std::vector<Vector2>* boundaries[] = {
        &innerBoundary,
        &outerBoundary
    };

    for (const auto* boundary : boundaries) {

        int n = static_cast<int>(boundary->size());

        for (int i = 0; i < n; i++) {

            Vector2 a = (*boundary)[i];
            Vector2 b = (*boundary)[(i + 1) % n];

            // Boundary segment direction
            Vector2 segment = {
                b.x - a.x,
                b.y - a.y
            };

            // Vector from ray origin to segment start
            Vector2 offset = {
                a.x - origin.x,
                a.y - origin.y
            };

            float denominator = cross(direction, segment);

            // Parallel lines do not have a unique intersection
            if (fabsf(denominator) < 0.0001f) {
                continue;
            }

            float t = cross(offset, segment) / denominator;
            float u = cross(offset, direction) / denominator;

            // Check whether intersection lies on both the ray
            // and the finite boundary segment
            if (t >= 0.0f &&
                t <= nearestDistance &&
                u >= 0.0f &&
                u <= 1.0f) {

                nearestDistance = t;
            }
        }
    }

    return nearestDistance;
}


Vector2 Track::GetStartPosition() const {
    return centerline.front();
}
const std::vector<Vector2>& Track::GetCenterline() const {
    return centerline;
}