// Axis-Aligned Bounding Boxes
#pragma once
#include <rayTracer.h>

class AABB {
public:
    AABB() = default;   // Empty intervals

    AABB(const Interval& x, const Interval& y, const Interval& z)
        : x_(x), y_(y), z_(z) 
    {
        pad_to_minimums();
    }

    AABB(const vec3& a, const vec3& b) {
    // Intervals determined by space between the two points
        x_ = (a.x <= b.x) ? Interval(a.x, b.x) : Interval(b.x, a.x);
        y_ = (a.y <= b.y) ? Interval(a.y, b.y) : Interval(b.y, a.y);
        z_ = (a.z <= b.z) ? Interval(a.z, b.z) : Interval(b.z, a.z);
    }
    AABB(const AABB& box1, const AABB& box2) {
        x_ = Interval(box1.x(), box2.x());
        y_ = Interval(box1.y(), box2.y());
        z_ = Interval(box1.z(), box2.z());
    }

    const Interval& axis_interval(int n) const {
        if (n == 1) return y_;
        if (n == 2) return z_;
        else return x_;
    }

    const Interval& x() const { return x_; }
    const Interval& y() const { return y_; }
    const Interval& z() const { return z_; }

    bool testHit(const Ray& ray, Interval ray_t) const {
        // When does it hit? When the ray intersects with all three axis within the same interval
        const vec3& rayDir = ray.direction();
        const vec3& rayOrig = ray.origin();

        for (int axis = 0; axis < 3; axis++) { // For x, y, z
            const Interval& ax = axis_interval(axis);
            const float dir_rec = 1.0f / rayDir.get_element(axis);

            // Intersection of axis (x) and ray (eye + t * dir): t = (x - e) / dir
            float t0 = (ax.min - rayOrig.get_element(axis)) * dir_rec;
            float t1 = (ax.max - rayOrig.get_element(axis)) * dir_rec;
    
            // If ray is negative, interval will be swapped
            if (t0 > t1) std::swap(t0, t1);

            if (t0 > ray_t.min) ray_t.min = t0;
            if (t1 < ray_t.max) ray_t.max = t1;

            // If true, the intersections dont occur in the same interval
            if (ray_t.max <= ray_t.min) return false; 

        }
        return true;
    }

    int longest_axis() const {
        if (x_.size() > y_.size())
            return x_.size() > z_.size() ? 0 : 2;
        else
            return y_.size() > z_.size() ? 1 : 2;
        
    }

    static const AABB empty, universe;

private:
    Interval x_, y_, z_;

    void pad_to_minimums(){
        float delta = 0.001;
        if (x_.size() < delta) x_ = x_.expand(delta);
        if (y_.size() < delta) y_ = y_.expand(delta);
        if (z_.size() < delta) z_ = z_.expand(delta);

    }

};
    
inline const AABB AABB::empty      = AABB(Interval::empty, Interval::empty, Interval::empty);
inline const AABB AABB::universe   = AABB(Interval::universe, Interval::universe, Interval::universe);
