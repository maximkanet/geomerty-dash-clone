#pragma once

/**
* Two-dimensional vector (x, y)
*/
struct Vector2 {
    float x, y;
    
    Vector2(float x, float y);
    Vector2();

    /**
    * Get new normalized vector
    */
    Vector2 normalized();

    /**
    * Normalize current vector
    */
    void normalize();

    /**
     * Invert vector
     */
    void invert();

    /**
     * Get new inverted vector
     */
    Vector2 inverted();

    /**
     * Dor product of the two vectors
     */
    static float dot(Vector2& first, Vector2& second);

    Vector2& operator= (const Vector2& other);
    Vector2& operator+=(const Vector2& other);
    Vector2& operator-=(const Vector2& other);
    Vector2& operator*=(const float scalar);
    Vector2& operator/=(const float scalar);
    
    friend Vector2 operator+(const Vector2& left, const Vector2& right);
    friend Vector2 operator-(const Vector2& left, const Vector2& right);
    
    friend Vector2 operator/(const Vector2& left, const float scalar);
    friend Vector2 operator/(const float scalar, const Vector2& right);
    friend Vector2 operator*(const Vector2& left, const float scalar);
    friend Vector2 operator*(const float scalar, const Vector2& right);
};