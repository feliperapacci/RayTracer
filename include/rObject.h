#pragma once

#include <rayTracer.h>

struct HitRecord {
    vec3 point;
    vec3 normal;
    float t;
};

class rObject {
public:
    virtual ~rObject() = default;
    virtual bool testHit(const Ray& r, const Interval& inter, HitRecord &rec) const = 0;
};

