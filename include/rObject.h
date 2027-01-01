#pragma once

#include <rayTracer.h>
#include <aabb.h>

class Material;

struct HitRecord {
    vec3 point;
    vec3 normal;
    std::shared_ptr<Material> material;
    float t;    // Time ray intersects with object
    float u;    // u texture coordinate
    float v;    // v texture coordinate
};

class rObject {
public:
    virtual ~rObject() = default;

    virtual bool testHit(const Ray& r, const Interval& inter, HitRecord &rec) const = 0;

    virtual AABB bounding_box() const = 0;
};

