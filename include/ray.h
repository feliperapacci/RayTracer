#pragma once

#include <rayTracer.h>

class Ray {
public:
    Ray() = default;
    Ray(const vec3& origin, const vec3& direction, float time) 
        : origin_(origin), direction_(direction), time_(time) {}
    Ray(const vec3& origin, const vec3& direction) 
        : origin_(origin), direction_(direction), time_(0.0f) {}

    vec3 at(float t) const {
        return origin_ + t * direction_;
    }
    const vec3& origin() const { return origin_; }
    const vec3& direction() const { return direction_; }
    float time() const { return time_; }


private:
    vec3 origin_;
    vec3 direction_;
    float time_;
};
