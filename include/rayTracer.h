#pragma once

// STL Headers
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <memory>
#include <utility>
#include <random>
#include <algorithm>

// Mathematical constants
const float PI = 3.14159265;

// Utility
inline float radians(float deg) {
    return deg * PI/ 180.0f;
}

// Returns a random float between 0 and 1
inline float random_float() {
    static std::uniform_real_distribution<float> distribution(0.0, 1.0);
    static std::mt19937 generator;
    return distribution(generator);
}

// Returns a random float between min and max
inline float random_float(float min, float max) {
    return min + (max - min) * random_float();
}

inline int random_int(int min, int max){
    return (int)(random_float(min, max+1));
}

// My Headers
#include <vec3.h>
#include <color.h>
#include <ray.h>
#include <interval.h>
