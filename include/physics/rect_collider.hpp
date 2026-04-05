#ifndef PHYSICS_RECT_COLLIDER_HPP
#define PHYSICS_RECT_COLLIDER_HPP

#include "../vector2.hpp"
#include <vector>

namespace physics {

    class RectCollider {
        unsigned int m_width, m_height;
        Vector2 m_position;
    public:
        /*
        * Create rectangle collider
        */
        explicit RectCollider(int w, int h);

        /*
        * Create rectangle collider and set coordinates
        */
        RectCollider(int x, int y, unsigned int w, unsigned int h);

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
        void set_position(int x, int y);

        /**
        * Get collider width
        */
        unsigned int get_width() const;

        /**
        * Get collider height
        */
        unsigned int get_height() const;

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
        double distance_to(RectCollider& other, Vector2& origin);
    };
} // namespace physics

#endif // !PHYSICS_RECT_COLLIDER_HPP
