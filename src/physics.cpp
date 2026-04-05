#include <iostream>
#include <algorithm>

#include "../include/physics/rect_collider.hpp"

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
    Vector2 center = Vector2{ m_width / 2, m_height / 2 };
    Vector2 left_top = this->m_position;
    left_top.x -= m_width / 2;
    left_top.y += m_height / 2;
    Vector2 right_top = left_top + Vector2{ m_width, 0.0 };
    Vector2 right_bottom = right_top + Vector2{ 0.0, m_height };
    Vector2 left_bottom = left_top + Vector2{ 0.0, m_height };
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