#pragma once

#include <rayTracer.h>

const float INF = std::numeric_limits<float>::infinity();

class Interval {
public:
    Interval() : min_(+INF), max_(-INF) {}    // empty interval
    Interval(float min, float max) : min_(min), max_(max) {}

    float size() const { return max_ - min_; }
    bool contains(float x) const { return x <= max_ && x >= min_; }
    bool surrounds(float x) const { return x < max_ && x > min_; }
    float clamp(float x) const {
        if (x < min_) return min_;
        if (x > max_) return max_;
        return x;
    }
    
    float max() const { return max_; }
    float min() const { return min_; }

    static const Interval empty, universe;

private:
    float min_, max_;
};

inline const Interval Interval::empty = Interval(+INF, - INF);
inline const Interval Interval::universe = Interval(-INF, +INF);
