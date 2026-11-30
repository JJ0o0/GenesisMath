#pragma once

#include <cmath>

namespace genesis::math {
    struct Vector3 {
        float x = 0.0f;
        float y = 0.0f;
        float z = 0.0f;

        Vector3 operator-() const {
            return {-this->x, -this->y, -this->z};
        }
        
        Vector3& operator+=(const Vector3& other) {
            this->x += other.x;
            this->y += other.y;
            this->z += other.z;
            return *this;
        }

        Vector3& operator-=(const Vector3& other) {
            this->x -= other.x;
            this->y -= other.y;
            this->z -= other.z;
            return *this;
        }

        Vector3& operator*=(float scalar) {
            this->x *= scalar;
            this->y *= scalar;
            this->z *= scalar;
            return *this;
        }

        Vector3& operator*=(const Vector3& other) {
            this->x *= other.x;
            this->y *= other.y;
            this->z *= other.z;
            return *this;
        }

        Vector3& operator/=(float scalar) {
            this->x /= scalar;
            this->y /= scalar;
            this->z /= scalar;
            return *this;
        }

        Vector3& operator/=(const Vector3& other) {
            this->x /= other.x;
            this->y /= other.y;
            this->z /= other.z;
            return *this;
        }

        friend Vector3 operator+(Vector3 a, const Vector3& b) {
            a += b;
            return a;
        }

        friend Vector3 operator-(Vector3 a, const Vector3& b) {
            a -= b;
            return a;
        }

        friend Vector3 operator*(Vector3 a, const Vector3& b) {
            a *= b;
            return a;
        }

        friend Vector3 operator*(Vector3 a, float scalar) {
            a *= scalar;
            return a;
        }

        friend Vector3 operator*(float scalar, Vector3 a) {
            a *= scalar;
            return a;
        }

        friend Vector3 operator/(Vector3 a, const Vector3& b) {
            a /= b;
            return a;
        }

        friend Vector3 operator/(Vector3 a, float scalar) {
            a /= scalar;
            return a;
        }

        float magnitude_squared() const {
            return (x * x) + (y * y) + (z * z);
        }

        float magnitude() const {
            return std::sqrt(magnitude_squared());
        }

        float distance_squared(const Vector3& other) const {
            Vector3 sub = other - *this;
            return sub.magnitude_squared();
        }

        float distance(const Vector3& other) const {
            return std::sqrt(distance_squared(other));
        }

        float dot(const Vector3& other) const {
            return (this->x * other.x) + (this->y * other.y) + (this->z * other.z);
        }

        Vector3 cross(const Vector3& other) const {
            return {
                (this->y * other.z) - (this->z * other.y),  
                (this->z * other.x) - (this->x * other.z),  
                (this->x * other.y) - (this->y * other.x)  
            };
        }

        Vector3 normalized() const {
            float mag = magnitude();
            if (mag == 0) {
                return *this;
            }

            return *this / mag;
        }

        Vector3& normalize() {
            *this = normalized();
            return *this;
        }
    };

    inline bool operator==(const Vector3& a, const Vector3& b) {
        return 
            (a.x == b.x) &&
            (a.y == b.y) &&
            (a.z == b.z);
    }
}