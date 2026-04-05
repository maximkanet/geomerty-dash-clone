#ifndef PHYSICS_RECT_COLLIDER_HPP
#define PHYSICS_RECT_COLLIDER_HPP

#include "../vector2.hpp"
#include <vector>

namespace physics {

    class RectCollider {
        double m_width, m_height;
        Vector2 m_position;
    public:
        /*
        * Create rectangle collider
        */
        explicit RectCollider(double w, double h);

        /*
        * Create rectangle collider and set coordinates
        */
        RectCollider(double x, double y, double w, double h);

        /**
        * Get collider position
        */
        Vector2 get_position() const;

        /**
        * Set collider position
        */
        void set_position(const Vector2& vec);

        /**
        * Set collider position
        */
        void set_position(double x, double y);

        /**
        * Get collider width
        */
        double get_width() const;

        /**
        * Get collider height
        */
        double get_height() const;

        /*
        * Calculate boundaries relative to the center of object.
        */
        std::vector<Vector2> get_bounds() const;

        /**
         * Check if another collider intersects
         */
        Vector2 overlaps(RectCollider& other) const;

        /**
         * Get distance to another collider
         */
        float distance_to(RectCollider& other, Vector2& origin);
    };
} // namespace physics

#endif // !PHYSICS_RECT_COLLIDER_HPP
