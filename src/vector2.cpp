#include "../include/vector2.hpp"
#include <math.h>

Vector2::Vector2() : Vector2(0.0f, 0.0f) {}
Vector2::Vector2(float x, float y) {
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

float Vector2::dot(Vector2& first, Vector2& second) {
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

Vector2& Vector2::operator*= (const float scalar) {
    *this = *this * scalar;
    return *this;
}

Vector2& Vector2::operator/= (const float scalar) {
    *this = *this / scalar;
    return *this;
}

Vector2 operator+(const Vector2& l, const Vector2& r) {
    return Vector2(l.x + r.x, l.y + r.y);
}

Vector2 operator-(const Vector2& l, const Vector2& r) {
    return Vector2(l.x - r.x, l.y - r.y);
}

Vector2 operator/(const Vector2& l, const float scalar) {
    return Vector2(l.x / scalar, l.y / scalar);
}

Vector2 operator/(const float scalar, const Vector2& r) {
    return r / scalar;
}

Vector2 operator*(const Vector2& l, const float scalar) {
    return Vector2(l.x * scalar, l.y * scalar);
}

Vector2 operator*(const float scalar, const Vector2& r) {
    return r * scalar;
}