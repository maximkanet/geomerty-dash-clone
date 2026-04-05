/**
* Two-dimensional vector (x, y)
*/
struct Vector2 {
    float x = 0.0f, y = 0.0f;
    
    /**
    * Get new normalized vector
    */
    Vector2& normalized();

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
    Vector2& inverted();

    Vector2& operator+(const Vector2& other);
    Vector2& operator-(const Vector2& other);
    Vector2& operator+=(const Vector2& other);
    Vector2& operator-=(const Vector2& other);
    Vector2& operator*(const Vector2& other);
    Vector2& operator*(const float scalar);
};