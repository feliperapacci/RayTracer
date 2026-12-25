#pragma once

#include <rayTracer.h>
#include <interval.h>
#include <vec3.h>

inline void write_color(std::ostream& out, const vec3& pixel_color) {
    // From [0, 1] to [0, 255]
    static const Interval intensity(0.000f, 0.999f);

    int r = (int)(256 * intensity.clamp(pixel_color.x));
    int g = (int)(256 * intensity.clamp(pixel_color.y));
    int b = (int)(256 * intensity.clamp(pixel_color.z));

    out << r << ", " << g << ", " << b << '\n';
}
