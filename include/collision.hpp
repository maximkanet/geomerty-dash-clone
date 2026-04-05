#include <vector>
#include "vector2.hpp"

class RectangleCollider {
    int width, height;
    Vector2 world_pos;
public:
    explicit RectangleCollider(int w, int h);
    RectangleCollider(int w, int h, int world_x, int world_y);

    /**
     * Check if another collider intersects 
     */
    Vector2& overlaps(RectangleCollider& other);

    /**
     * Get distance to another collider
     */
    float distance_to(RectangleCollider& other, Vector2& origin);
};

class PathCollider {
    std::vector<Vector2> path_points;
    Vector2 world_pos;
public:
    explicit PathCollider(std::vector<Vector2> points);
    PathCollider(std::vector<Vector2> points, Vector2 world_pos);

    /**
     * Check if another collider intersects
     */
    Vector2& overlaps(RectangleCollider& other);
};