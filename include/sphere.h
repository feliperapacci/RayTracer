#pragma once

#include <rObject.h>
#include <rayTracer.h>

class Sphere : public rObject {
public:
    Sphere(const vec3& center, float radius, std::shared_ptr<Material> material) 
        : center_(center), radius_(std::fmax(0, radius)), material_(material) {}
    ~Sphere() = default;

    bool testHit(const Ray& r, const Interval& inter, HitRecord& rec) const override {
        auto oc = center_ - r.origin();
        float a = dot(r.direction(), r.direction());
        float b = -2.0f * dot(r.direction(), oc);
        float c = dot(oc, oc) - (radius_ * radius_);
        float discriminant  = b*b - 4 * a * c;
        if (discriminant < 0.0f)
            return false;
        
        // Get valid root (if exists)
        float sqrtd = sqrtf(discriminant);
        float t = 0.5f * (-b - sqrtd) / a;
        if (!inter.surrounds(t)) {
            t = 0.5f * (-b + sqrtd) / a;
            if (!inter.surrounds(t)) 
                return false;
        }
        
        // Modify HitRecord and return
        rec.t = t;
        rec.point = r.at(t);
        rec.normal = (rec.point - center_) / radius_;
        rec.material = material_;
        return true;
    }

    const vec3 &center() const { return center_; }
    const float &radius() const { return radius_; }

private:
    vec3 center_;
    float radius_;
    std::shared_ptr<Material> material_;
};
