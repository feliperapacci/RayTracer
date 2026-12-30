#pragma once

#include <rayTracer.h>
#include <rObject.h>
#include <aabb.h>

class rObjectList : public rObject {
public:
    std::vector<std::shared_ptr<rObject>> objects_;

    rObjectList() = default;
    rObjectList(std::shared_ptr<rObject> obj) { add(obj); }

    void add(std::shared_ptr<rObject> obj) { objects_.push_back(obj); }

    bool testHit(const Ray& ray, const Interval& inter, HitRecord& record) const override {
        HitRecord tempRec {};
        float closest_hit = inter.max;
        bool hit_anything = false;

        for (const auto& obj : objects_) {
            if (obj->testHit(ray, Interval(inter.min, closest_hit), tempRec)) {
                closest_hit = tempRec.t;
                record = tempRec;
                hit_anything = true; 
             }
        }
        return hit_anything;
    }
    
    AABB bounding_box() const override { return bbox_; }

private:
    AABB bbox_;
};
