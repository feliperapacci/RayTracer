#pragma once

#include <rObject.h>
#include <rayTracer.h>

class Sphere : public rObject {
public:
    // Stationary Sphere
    Sphere(const vec3& center, float radius, std::shared_ptr<Material> material) 
        : center_(center, vec3(0.0f)), radius_(std::fmax(0, radius)), material_(material)
    {
        vec3 radius_vec = vec3(radius_, radius_, radius_); 
        bbox_ = AABB(center - radius_vec, center + radius_vec);
    }
    
    // Moving Sphere (From center1 to center2)
    Sphere(const vec3& center1, const vec3& center2, float radius, std::shared_ptr<Material> material) 
        : center_(center1, center2 - center1), radius_(std::fmax(0, radius)), material_(material) 
    {
        vec3 rvec = vec3(radius_, radius_, radius_);
        AABB box1 {center1 - rvec, center1 + rvec};
        AABB box2 {center2 - rvec, center1 + rvec};
        bbox_ = AABB(box1, box2);
    }

    ~Sphere() = default;

    bool testHit(const Ray& r, const Interval& inter, HitRecord& rec) const override {
        vec3 current_center = center_.at(r.time());
        auto oc = current_center - r.origin();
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
        rec.normal = (rec.point - current_center) / radius_;
        rec.material = material_;
        get_sphere_uv(rec.normal, rec.u, rec.v);
        return true;
    }

    AABB bounding_box() const override { return bbox_; }

    const Ray &center() const { return center_; }
    const float &radius() const { return radius_; }

private:
    Ray center_;
    float radius_;
    std::shared_ptr<Material> material_;
    AABB bbox_;

    void get_sphere_uv(const vec3& p, float& u, float& v) const {
        float theta = std::acos(-p.y);
        float phi = std::atan2(-p.z, p.x) + PI;

        u = phi / (2*PI);
        v = theta / PI;
    }
};
