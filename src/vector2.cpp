#include "../include/vector2.hpp"
#include <cmath>

Vector2::Vector2(int x, int y) : x(x), y(y) {}

Vector2::Vector2() : x(0), y(0) {}

Vector2 Vector2::normalized() {
    Vector2 norm(x, y);
    norm.normalize();
    return norm;
}

void Vector2::normalize() {
    double m = std::sqrt(x * x + y * y);
    this->x = this->x / m;
    this->y = this->y / m;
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
    this->x += other.x;
    this->y += other.y;
    return *this;
}

Vector2& Vector2::operator-= (const Vector2& other) {
    this->x -= other.x;
    this->y -= other.y;
    return *this;
}

Vector2& Vector2::operator*= (const int scalar) {
    this->x *= scalar;
    this->y *= scalar;
    return *this;
}

Vector2& Vector2::operator/= (const int scalar) {
    this->x /= scalar;
    this->y /= scalar;
    return *this;
}

Vector2 operator+ (Vector2 left, const Vector2& right) {
    left += right;
    return left;
}

Vector2 operator- (Vector2 left, const Vector2& right) {
    left -= right;
    return left;
}

Vector2 operator/ (Vector2 left, const int scalar) {
    left /= scalar;
    return left;
}

Vector2 operator/ (const int scalar, Vector2 right) {
    right /= scalar;
    return right;
}

Vector2 operator* (Vector2 left, const int scalar) {
    left *= scalar;
    return left;
}

Vector2 operator* (const int scalar, Vector2 right) {
    right *= scalar;
    return right;
}

bool operator== (const Vector2& lhs, const Vector2& rhs) {
    return lhs.x == rhs.x && lhs.y == rhs.y;
}
bool operator!= (const Vector2& lhs, const Vector2& rhs) {
    return !(lhs == rhs);
}