#include <vector>
#include "vector2.hpp"

class RectCollider {
    double width, height;
    Vector2 position = { 0.0, 0.0 };
public:
    /*
    * Create rectangle collider
    */
    explicit RectCollider(double w, double h);

    /*
    * Create rectangle collider and set coordinates
    */
    RectCollider(double x, double y, double w, double h);

    Vector2 get_position() const;
    void set_position(const Vector2& vec);
    void set_position(double x, double y);

    double get_width() const;
    double get_height() const;

    /*
    * Calculate boundaries relative to the center of object.
    */
    std::vector<Vector2> get_bounds() const;

    /**
     * Check if another collider intersects 
     */
    Vector2& overlaps(RectCollider& other);

    /**
     * Get distance to another collider
     */
    float distance_to(RectCollider& other, Vector2& origin);
};

struct collision_info {
    bool overlaps = false;
    double depth_x = 0.0, depth_y = 0.0;
    Vector2 normal = { 0.0, 0.0 };
};

collision_info check_intersection(const RectCollider& rhs, const RectCollider& lhs);