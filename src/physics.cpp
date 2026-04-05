#include <iostream>
#include <algorithm>

#include "../include/physics/rect_collider.hpp"
#include "../include/physics/physics.hpp"

using namespace physics;

RectCollider::RectCollider(double w, double h) 
    : RectCollider(0,0, w, h) {}

RectCollider::RectCollider(double x, double y, double w, double h) {
    if (w < 0) throw std::exception("Collider width cannot be negative");
    if (h < 0) throw std::exception("Collider height cannot be negative");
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

Vector2 RectCollider::overlaps(RectCollider& rhs) const {
    Vector2 l_left_top_corner = m_position - Vector2{ m_width / 2, m_height / 2 };
    Vector2 r_left_top_corner = rhs.m_position - Vector2{ rhs.m_width / 2, rhs.m_height / 2 };

    Vector2 l_min = l_left_top_corner;
    Vector2 l_max = l_left_top_corner + Vector2{ m_width, m_height };

    Vector2 r_min = r_left_top_corner;
    Vector2 r_max = r_left_top_corner + Vector2{ rhs.m_width, rhs.m_height };

    if (l_min.x < r_max.x && r_min.x < l_max.x &&
        l_min.y < r_max.y && r_min.y < l_max.y) {
        double depth_x = std::min(l_max.x, r_max.x) - std::max(l_min.x, r_min.x);
        double depth_y = std::min(l_max.y, r_max.y) - std::max(l_min.y, r_min.y);

        // Get depth
        if (depth_x > depth_y) {
            return Vector2{ l_min.x > r_min.x ? depth_x : -depth_x, 0.0 };
        }
        else if (depth_y > depth_x) {
            return Vector2{ 0.0, l_min.y > r_min.y ? depth_y : -depth_y };
        }
    }
    return Vector2{ 0.0, 0.0 };
}

std::vector<Vector2> RectCollider::get_bounds() const {
    Vector2 left_top = { m_position.x - m_width / 2, m_position.y + m_height / 2};
    Vector2 right_top = left_top + Vector2{ m_width, 0.0 };
    Vector2 right_bottom = left_top + Vector2{ m_width, -m_height };
    Vector2 left_bottom = left_top + Vector2{ 0.0, -m_height };
    return { left_top, right_top,
        right_bottom, left_bottom };
}

//collision_info check_intersection(const RectCollider& lhs, const RectCollider& rhs) {
//    // AABB algorithm
//    auto l_bounds = lhs.get_bounds();
//    auto r_bounds = rhs.get_bounds();
//
//    double l_x_min = l_bounds[0].x;
//    double l_x_max = l_bounds[1].x;
//    double r_x_min = r_bounds[0].x;
//    double r_x_max = r_bounds[1].x;
//
//    double l_y_min = l_bounds[0].y;
//    double l_y_max = l_bounds[3].y;
//    double r_y_min = r_bounds[0].y;
//    double r_y_max = r_bounds[3].y;
//
//    if (l_x_min < r_x_max && l_x_max > r_x_min &&
//        l_y_min < r_y_max && l_y_max > r_y_min) {
//        double depth_x = std::min(l_x_max, r_x_max) - std::max(l_x_min, r_x_min);
//        double depth_y = std::min(l_y_max, r_y_max) - std::max(l_y_min, r_y_min);
//        // Get depth
//        double depth = std::min({ depth_x, depth_y });
//        // Get intersection normal
//        Vector2 normal;
//        if (depth == depth_x) {
//            normal.x = l_x_min < r_x_min ? -1.0 : 1.0;
//        }
//        else {
//            normal.y = l_y_min < r_y_min ? -1.0 : 1.0;
//        }
//        return { true, depth_x, depth_y, normal };
//    }
//    return {};
//}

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
    if (direct.x > 0 && a_max.x - b_min.x > 0.0) {
        // a on the left of b
        // collision detected ...
        depth.x = a_max.x - b_min.x;
    }
    else if (direct.x < 0 && b_max.x - a_min.x > 0.0) {
        // b on the left of the a
        // Collision detected
        depth.x = b_max.x - a_min.x;
    }

    // For y axis
    if (direct.y > 0 && a_max.y - b_min.y > 0.0) {
        // a on the left of b
        // collision detected ...
        depth.y = a_max.y - b_min.y;
    }
    else if (direct.y < 0 && b_max.y - a_min.y > 0.0) {
        // b on the left of the a
        // Collision detected
        depth.y = (b_max.y - a_min.y);
    }

    if (depth.x != 0.0 && depth.y != 0.0) { 
        // TODO Find the shortest axis
        return depth;
    }

    return Vector2{ 0.0, 0.0 };
}
