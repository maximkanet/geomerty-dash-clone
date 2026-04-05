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

    /**
     * Dor product of the two vectors
     */
    static float dot(Vector2& first, Vector2& second);

    Vector2& operator= (const Vector2& other);

    Vector2& operator+(const Vector2& other);
    Vector2& operator-(const Vector2& other);
    Vector2& operator+=(const Vector2& other);
    Vector2& operator-=(const Vector2& other);
    Vector2& operator/(const float scalar);
    Vector2& operator*(const float scalar);
};