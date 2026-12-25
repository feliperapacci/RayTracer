#pragma once

// STL Headers
#include <cmath>
#include <iostream>
#include <limits>
#include <memory>

// My Headers
#include <vec3.h>
#include <color.h>
#include <ray.h>
#include <interval.h>

// Mathematical constants
const float PI = 3.14159265;

// Utility
inline float deg_to_rad(float deg) {
    return deg * PI/ 180.0f;
}

