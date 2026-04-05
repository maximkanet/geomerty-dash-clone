#include <iostream>
#include <algorithm>

#include "../include/physics/rect_collider.hpp"
#include "../include/physics/physics.hpp"

using namespace physics;

RectCollider::RectCollider(double w, double h) 
    : RectCollider(0,0, w, h) {}

RectCollider::RectCollider(double x, double y, double w, double h) {
    this->m_width = w;
    this->m_height = h;
    this->m_position = Vector2{ x, y };
}

Vector2 RectCollider::get_position() const {
    return m_position;
}

void RectCollider::set_position(const Vector2& vec) {
    this->set_position(vec.x, vec.y);
}
void RectCollider::set_position(double x, double y) {
    this->m_position.x = x;
    this->m_position.y = y;
}

double RectCollider::get_width() const
{
    return this->m_width;
}

double RectCollider::get_height() const
{
    return this->m_height;
}

std::vector<Vector2> RectCollider::get_bounds() const {
    Vector2 left_top(m_position.x - m_width / 2, m_position.y + m_height / 2);
    Vector2 right_top = left_top + Vector2(m_width, 0);
    Vector2 right_bottom = left_top + Vector2(m_width, -m_height);
    Vector2 left_bottom = left_top + Vector2(0, -m_height);
    return { left_top, right_top,
        right_bottom, left_bottom };
}

Vector2 physics::compute_collision(RectCollider& lhs, RectCollider& rhs)
{
    // AABB algorithm

    Vector2 depth = { 0.0, 0.0 };
    Vector2 direct = rhs.get_position() - lhs.get_position();

    auto a_bounds = lhs.get_bounds();
    auto b_bounds = rhs.get_bounds();

    Vector2 a_max = a_bounds[1];
    Vector2 a_min = a_bounds[3];
    Vector2 b_max = b_bounds[1];
    Vector2 b_min = b_bounds[3];

    // For x axis
    if (direct.x >= 0 && a_max.x - b_min.x > 0) {
        // a on the left of b
        // collision detected ...
        depth.x = a_max.x - b_min.x;
    }
    else if (direct.x < 0 && b_max.x - a_min.x > 0) {
        // b on the left of the a
        // Collision detected
        depth.x = b_max.x - a_min.x;
    }

    // For y axis
    if (direct.y >= 0 && a_max.y - b_min.y > 0) {
        // a on the left of b
        // collision detected ...
        depth.y = a_max.y - b_min.y;
    }
    else if (direct.y < 0 && b_max.y - a_min.y > 0) {
        // b on the left of the a
        // Collision detected
        depth.y = (b_max.y - a_min.y);
    }

    if (depth.x != 0 && depth.y != 0) { 
        // TODO Find the shortest axis
        return depth;
    }

    return Vector2{ 0, 0 };
}
