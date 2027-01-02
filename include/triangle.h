#pragma once

#include <rayTracer.h>
#include <rObject.h>

class Triangle : public rObject {
public:
    Triangle(const vec3& a, const vec3& b, const vec3& c, std::shared_ptr<Material> mat)
        : a_(a), b_(b), c_(c), mat_(mat)
    {
        set_bounding_box();
        vec3 n = cross(b_ - a_, c_ - a_);
        normal_ = normalize(n);
        D_ = dot(a_, normal_);
        w_ = n / dot(n,n);
    }

    AABB bounding_box() const override { return bbox_; }

    bool testHit(const Ray& ray, const Interval& ray_t, HitRecord& rec) const override {
        // t = (D - n.ro) / (n.rd)
        float denominator = dot(normal_, ray.direction());
        if (std::fabs(denominator) < 1e-5f)
            return false;

        float t = (D_ - dot(normal_, ray.origin())) / denominator;
        if (!ray_t.contains(t))
            return false;

        // Barycentric
        vec3 p = ray.at(t) - a_;
        float alpha = dot(w_, cross(p, c_));
        if (alpha < 0 || alpha > 1) return false;

        float beta = dot(w_, cross(b_, p));
        if (beta < 0 || beta + alpha > 1) return false;

        rec.t = t;
        rec.point = ray.at(t);
        rec.material = mat_;
        rec.u = alpha;
        rec.v = beta;

        // Make normal face correct direction
        if (dot(normal_, -ray.direction()) < 0.0f)
            rec.normal = -normal_;
        else
            rec.normal = normal_;

        return true;
    }


private:
    vec3 a_, b_, c_;
    vec3 normal_;
    std::shared_ptr<Material> mat_;
    vec3 w_;
    float D_;
    AABB bbox_;

    virtual void set_bounding_box() {
        auto box1 = AABB(a_, b_);        
        auto box2 = AABB(a_, c_);
        bbox_ = AABB(box1, box2);
    }
};
