#pragma once

#include <rObject.h>
#include <vec3.h>

class Sphere : public rObject {
public:
    Sphere(const vec3& center, float radius) : center_(center), radius_(std::fmax(0, radius)) {}
    ~Sphere() = default;

    float testHit(const Ray& r) const override {
        auto oc = center_ - r.origin();
        float a = dot(r.direction(), r.direction());
        float b = -2.0f * dot(r.direction(), oc);
        float c = dot(oc, oc) - (radius_ * radius_);
        float discriminant  = b*b - 4 * a * c;
        if (discriminant < 0.0f)
            return -1.0f;
        else 
            return (-b - std::sqrt(discriminant))/(2.0f * a);
    }

private:
    vec3 center_;
    float radius_;
};
