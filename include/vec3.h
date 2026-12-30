#pragma once

#include <rayTracer.h>

class vec3 {
public:
    // Members
    float x{}, y{}, z{};

    // Constructors
    vec3() = default;
    constexpr vec3(float s1, float s2, float s3) : x(s1), y(s2), z(s3) {}
    constexpr vec3(float s) : x(s), y(s), z(s) {}

    // Iterative access
    float get_element(int i) const {
        if (i == 1) return y;
        if (i == 2) return z;
        else return x;
    }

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
    constexpr vec3 operator*(const vec3& v) const {
        return vec3(x*v.x, y*v.y, z*v.z);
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
        return std::sqrtf(x*x + y*y + z*z);
    }

    static vec3 random() {
        return vec3(random_float(), random_float(), random_float());
    }

    static vec3 random(float min, float max) {
        return vec3(random_float(min, max), random_float(min, max), random_float(min, max));
    }
    
    bool near_zero() const {
        float e = 1e-6f;    // Epsilon
        return (std::fabsf(x) < e && std::fabs(y) < e && std::fabs(z) < e);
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

inline vec3 random_unit_vector() {
    // This algorithm ensures that this function yields randomly distributed results
    while (true) {
        auto randvec = vec3::random(-1, 1);
        auto lensq = dot(randvec, randvec);
        if (1e-23 < lensq && lensq <= 1)
            return randvec /std::sqrtf(lensq);
    }
}

inline vec3 random_on_hemisphere(const vec3& normal) {
    vec3 unit_vec = random_unit_vector();
    if (dot(unit_vec, normal) > 0.0f)
        return unit_vec;
    else
        return -unit_vec;
}

inline vec3 reflect(const vec3& v, const vec3& n) {
    return v - 2.0f * dot(v, n)*n;
}

inline vec3 refract(const vec3& uv, const vec3& n, float eta_over_eta_prime) {
    float cos_theta = std::fminf(dot(-uv, n), 1.0f);
    vec3 out_perp = eta_over_eta_prime * (uv + cos_theta * n);
    vec3 out_para = -sqrtf(1.0f - dot(out_perp, out_perp)) * n;
    return out_perp + out_para;
}

inline vec3 random_in_unit_disk() {
    while (true) {
        auto p = vec3(random_float(-1, 1), random_float(-1, 1), 0);
        if (dot(p, p) < 1)
            return p;
    }
}
