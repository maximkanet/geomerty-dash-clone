#include "../include/collision.hpp"
#include <iostream>
#include <algorithm>

RectCollider::RectCollider(double w, double h) 
    : RectCollider(0,0, w, h) {}

RectCollider::RectCollider(double x, double y, double w, double h) {
    if (w < 0) throw std::exception("Collider width cannot be negative");
    if (h < 0) throw std::exception("Collider height cannot be negative");
    this->width = w;
    this->height = h;
    this->position = Vector2{ x, y };
}

Vector2 RectCollider::get_position() const {
    return position;
}

void RectCollider::set_position(const Vector2& vec) {
    this->set_position(vec.x, vec.y);
}
void RectCollider::set_position(double x, double y) {
    this->position.x = x;
    this->position.y = y;
}

double RectCollider::get_width() const
{
    return this->width;
}

double RectCollider::get_height() const
{
    return this->height;
}

std::vector<Vector2> RectCollider::get_bounds() const {
    Vector2 left_top = this->position;
    Vector2 right_top = this->position + Vector2{ width, 0 };
    Vector2 right_bottom = this->position + Vector2{ width, height };
    Vector2 left_bottom = this->position + Vector2{ 0, height };
    Vector2 center = Vector2{ width / 2, height / 2 };
    return { left_top - center, right_top - center,
        right_bottom - center, left_bottom - center };
}

collision_info check_intersection(const RectCollider& lhs, const RectCollider& rhs) {
    // AABB algorithm
    auto l_bounds = lhs.get_bounds();
    auto r_bounds = rhs.get_bounds();

    double l_x_min = l_bounds[0].x;
    double l_x_max = l_bounds[1].x;
    double r_x_min = r_bounds[0].x;
    double r_x_max = r_bounds[1].x;

    double l_y_min = l_bounds[0].y;
    double l_y_max = l_bounds[3].y;
    double r_y_min = r_bounds[0].y;
    double r_y_max = r_bounds[3].y;

    if (l_x_min < r_x_max && l_x_max > r_x_min &&
        l_y_min < r_y_max && l_y_max > r_y_min) {
        double depth_x = std::min(l_x_max, r_x_max) - std::max(l_x_min, r_x_min);
        double depth_y = std::min(l_y_max, r_y_max) - std::max(l_y_min, r_y_min);
        // Get depth
        double depth = std::min({ depth_x, depth_y });
        // Get intersection normal
        Vector2 normal;
        if (depth == depth_x) {
            normal.x = l_x_min < r_x_min ? -1.0 : 1.0;
        }
        else {
            normal.y = l_y_min < r_y_min ? -1.0 : 1.0;
        }
        return { true, depth_x, depth_y, normal };
    }
    return {};
}