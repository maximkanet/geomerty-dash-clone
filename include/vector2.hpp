#ifndef VECTOR2_HPP // include guard
#define VECTOR2_HPP

/**
* Two-dimensional vector (x, y)
*/
struct Vector2 {
    double x, y;
    
    Vector2(double x, double y);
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
    static double dot(Vector2& first, Vector2& second);

    Vector2& operator= (const Vector2& other);
    Vector2& operator+=(const Vector2& other);
    Vector2& operator-=(const Vector2& other);
    Vector2& operator*=(const double scalar);
    Vector2& operator/=(const double scalar);
    
    friend Vector2 operator+(const Vector2& left, const Vector2& right);
    friend Vector2 operator-(const Vector2& left, const Vector2& right);
    
    friend Vector2 operator/(const Vector2& left, const double scalar);
    friend Vector2 operator/(const double scalar, const Vector2& right);
    friend Vector2 operator*(const Vector2& left, const double scalar);
    friend Vector2 operator*(const double scalar, const Vector2& right);

    friend bool operator==(const Vector2& lhs, const Vector2& rhs);
    friend bool operator!=(const Vector2& lhs, const Vector2& rhs);
};

#endif // !VECTOR2_HPP