#pragma once

#include <vec3.h>
#include <ray.h>

class rObject {
public:
    virtual ~rObject() = default;
    virtual float testHit(const Ray& r) const = 0;
};
