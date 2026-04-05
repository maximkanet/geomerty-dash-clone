#include "../include/vector2.hpp"
#include <cmath>

Vector2::Vector2() : Vector2(0.0, 0.0) {}
Vector2::Vector2(double x, double y) {
    this->x = x;
    this->y = y;
}

Vector2 Vector2::normalized() {
    Vector2 norm(x, y);
    norm.normalize();
    return norm;
}

void Vector2::normalize() {
    float m = std::sqrtf(x * x + y * y);
    this->x /= m;
    this->y /= m;
}

void Vector2::invert() {
    x = -x;
    y = -y;
}

Vector2 Vector2::inverted() {
    return Vector2(-x, -y);
}

double Vector2::dot(Vector2& first, Vector2& second) {
    return first.x * second.x + first.y * second.y;
}

Vector2& Vector2::operator=(const Vector2& other) {
    this->x = other.x;
    this->y = other.y;
    return *this;
}

Vector2& Vector2::operator+= (const Vector2& other) {
    *this = *this + other;
    return *this;
}

Vector2& Vector2::operator-= (const Vector2& other) {
    *this = *this - other;
    return *this;
}

Vector2& Vector2::operator*= (const double scalar) {
    *this = *this * scalar;
    return *this;
}

Vector2& Vector2::operator/= (const double scalar) {
    *this = *this / scalar;
    return *this;
}

Vector2 operator+(const Vector2& l, const Vector2& r) {
    return Vector2(l.x + r.x, l.y + r.y);
}

Vector2 operator-(const Vector2& l, const Vector2& r) {
    return Vector2(l.x - r.x, l.y - r.y);
}

Vector2 operator/(const Vector2& l, const double scalar) {
    return Vector2(l.x / scalar, l.y / scalar);
}

Vector2 operator/(const double scalar, const Vector2& r) {
    return r / scalar;
}

Vector2 operator*(const Vector2& l, const double scalar) {
    return Vector2(l.x * scalar, l.y * scalar);
}

Vector2 operator*(const double scalar, const Vector2& r) {
    return r * scalar;
}

bool operator==(const Vector2& lhs, const Vector2& rhs) {
    return lhs.x == rhs.x && lhs.y == rhs.y;
}

bool operator!=(const Vector2& lhs, const Vector2& rhs) {
    return !(lhs == rhs);
}