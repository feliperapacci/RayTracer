#pragma once

#include <rayTracer.h>

const float INF = std::numeric_limits<float>::infinity();

class Interval {
public:
    float min, max;

    Interval() : min(+INF), max(-INF) {}    // empty interval

    Interval(float min, float max) : min(min), max(max) {}

    Interval(const Interval& a, const Interval& b) {
        min = a.min <= b.min ? a.min : b.min;
        max = a.max >= b.max ? a.max : b.max;
    }

    float size() const { return max - min; }
    bool contains(float x) const { return x <= max && x >= min; }
    bool surrounds(float x) const { return x < max && x > min; }
    float clamp(float x) const {
        if (x < min) return min;
        if (x > max) return max;
        return x;
    }
    Interval expand(float epsilon) const {
        float padding = epsilon / 2.0f;
        return Interval(min - padding, max + padding);
    }
    
    // float max() const { return max_; }
    // float min() const { return min_; }

    static const Interval empty, universe;
};

inline const Interval Interval::empty = Interval(+INF, - INF);
inline const Interval Interval::universe = Interval(-INF, +INF);
