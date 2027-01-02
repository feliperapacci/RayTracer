#pragma once

#include <rayTracer.h>
#include <rObject.h>

class Quad : public rObject { 
public:
    Quad(const vec3& Q, const vec3& u, const vec3& v, std::shared_ptr<Material> mat) 
        : Q_(Q), v_(v), u_(u), mat_(mat)
    {
        set_bounding_box();
        vec3 n = cross(u_, v_);
        normal_  = normalize(n);
        D_ = dot(Q_, normal_);
        w_ = n / dot(n, n);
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
        
        // Does it intersect with quad, rather than entire plane? (+TexCoords)
        vec3 p = ray.at(t) - Q_;
        float alpha = dot(w_, cross(p, v_));
        if (alpha < 0 || alpha > 1) return false;

        float beta = dot(w_, cross(u_, p));
        if (beta < 0 || beta > 1) return false;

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
    vec3 Q_, u_, v_;
    vec3 w_;
    std::shared_ptr<Material> mat_ {};
    AABB bbox_;
    vec3 normal_;
    float D_;

    virtual void set_bounding_box() {
        auto bbox_diagonal1 = AABB(Q_, Q_ + u_ + v_);
        auto bbox_diagonal2 = AABB(Q_ + u_, Q_ + v_);
        bbox_ = AABB(bbox_diagonal1, bbox_diagonal2);
    }
};


