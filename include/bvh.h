#pragma once
// Bounding Volume Hierarchy

#include <rayTracer.h>
#include <rObject.h>
#include <rObjectList.h>
#include <aabb.h>


class BVHnode : public rObject {
public:
    BVHnode(rObjectList list) : BVHnode(list.objects_, 0, list.objects_.size()) {}

    BVHnode(std::vector<std::shared_ptr<rObject>>& objects, std::size_t start, std::size_t end) {
        // Start with a bounding box that contains all objects in the scene
        bbox_ = AABB::empty;
        for (size_t i = start; i < end; i++) {
            bbox_ = AABB(bbox_, objects[i]->bounding_box());
        }

        int axis = bbox_.longest_axis();

        auto comparator = (axis == 0)   ? box_x_compare
                        : (axis == 1)   ? box_y_compare
                                        : box_z_compare; 

        if (start >= end) {
            std::cerr << "Error: start >= end in BVHnode constructor\n";
        }

        size_t span = end - start;

        if (span == 1) {
            left_ = right_ = objects[start];
        }
        else if (span == 2) {
            left_ = objects[start];
            right_ = objects[start + 1];
        }
        else {
            std::sort(std::begin(objects) + start, std::begin(objects) + end, comparator);

            std::size_t mid = start + span/2;
            left_ = std::make_shared<BVHnode>(objects, start, mid);
            right_ = std::make_shared<BVHnode>(objects, mid, end);
        }

        bbox_ = AABB(left_->bounding_box(), right_->bounding_box());
    }


    bool testHit(const Ray& ray, const Interval& ray_t, HitRecord& rec) const override {

        if (!bbox_.testHit(ray, ray_t))
            return false;

        bool hit_left = left_->testHit(ray, ray_t, rec);
        bool hit_right = right_->testHit(ray, Interval(ray_t.min, hit_left ? rec.t : ray_t.max), rec);

        return hit_left || hit_right;
    }

    AABB bounding_box() const override { return bbox_; }

private:
    std::shared_ptr<rObject> left_;
    std::shared_ptr<rObject> right_;
    AABB bbox_;

    static bool box_compare(const std::shared_ptr<rObject> a, const std::shared_ptr<rObject> b, int axis) {
        Interval a_int = a->bounding_box().axis_interval(axis);  
        Interval b_int = b->bounding_box().axis_interval(axis);  
        return a_int.min < b_int.min;
    }
    static bool box_x_compare(const std::shared_ptr<rObject> &a, const std::shared_ptr<rObject> &b) {
        return box_compare(a, b, 0);
    }
    static bool box_y_compare(const std::shared_ptr<rObject> &a, const std::shared_ptr<rObject> &b) {
        return box_compare(a, b, 1);
    }
    static bool box_z_compare(const std::shared_ptr<rObject> &a, const std::shared_ptr<rObject> &b) {
        return box_compare(a, b, 2);
    }
};
