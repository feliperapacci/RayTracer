#pragma once

#include <rObject.h>

#include <rayTracer.h>
#include <vector>

class rObjectList {
public:
    std::vector<std::shared_ptr<rObject>> objects_;

    rObjectList() = default;

    void add(std::shared_ptr<rObject> obj) { objects_.push_back(obj); }

    bool testHits(const Ray& ray, HitRecord& record) {
        HitRecord tempRec {};
        float closest_hit = std::numeric_limits<float>::max();
        bool hit_anything = false;

        for (const auto& obj : objects_) {
            if (obj->testHit(ray, tempRec) && tempRec.t < closest_hit) {
                closest_hit = tempRec.t;
                record = tempRec;
                hit_anything = true; 
             }
        }
        return hit_anything;
    }
};
