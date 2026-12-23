#pragma once

#include <cmath>
#include <iostream>

class vec3 {
public:
    // Members
    float x{}, y{}, z{};

    // Constructors
    vec3() = default;
    constexpr vec3(float s1, float s2, float s3) : x(s1), y(s2), z(s3) {}
    constexpr vec3(float s) : x(s), y(s), z(s) {}

    // Arithmetic Operations
    constexpr vec3 operator-() const { 
        return vec3(-x, -y, -z); 
    }
    constexpr vec3 operator+(const vec3& v) const {
        return vec3(x+v.x, y+v.y, z+v.z);
    }
    constexpr vec3 operator-(const vec3& v) const {
        return vec3(x-v.x, y-v.y, z-v.z);
    }

    // Arithmetic operations that mutate members
    constexpr vec3& operator+=(const vec3& v) { 
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }
    constexpr vec3& operator*=(float t) {
        x *= t;
        y *= t;
        z *= t;
        return *this;
    }
    constexpr vec3& operator/=(float t) {
        return *this *= 1/t;
    }

    // Other 3D vector operations
    float length() const {
        return std::sqrt(x*x + y*y + z*z);
    }

};

// Vector Utility
inline std::ostream& operator<<(std::ostream& out, const vec3& v) {
    return out << v.x << ", " << v.y << ", " << v.z;
}
constexpr inline vec3 operator*(float t, const vec3& v) {
    return vec3(t*v.x, t*v.y, t*v.z);
}
constexpr inline vec3 operator*(const vec3& v, float t) {
    return t * v;
} 
constexpr inline vec3 operator/(const vec3& v, float t) {
    return v * (1/t);
}
constexpr inline float dot(const vec3& u, const vec3 &v) {
    return u.x*v.x + u.y*v.y + u.z*v.z;
}
constexpr inline vec3 cross(const vec3& u, const vec3 &v){
    float i = u.y*v.z - u.z*v.y;
    float j = u.z*v.x - u.x*v.z;
    float k = u.x*v.y - u.y*v.x;
    return vec3(i, j, k);
}
inline vec3 normalize(const vec3& v){
    return v / v.length();
}


