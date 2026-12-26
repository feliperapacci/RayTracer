#pragma once

#include <rayTracer.h>
#include <interval.h>
#include <vec3.h>

inline float linear_to_gamma(float linear) {
    if (linear > 0) {
        return std::sqrtf(linear);
    }
    std::cerr << linear << std::endl;
    return 0.0f;
}
inline void write_color(std::ostream& out, const vec3& pixel_color) {
    // From [0, 1] to [0, 255]
    static const Interval intensity(0.000f, 0.999f);

    float r = linear_to_gamma(pixel_color.x);
    float g = linear_to_gamma(pixel_color.y);
    float b = linear_to_gamma(pixel_color.z);

    int rbyte = (int)(256 * intensity.clamp(r));
    int gbyte = (int)(256 * intensity.clamp(g));
    int bbyte = (int)(256 * intensity.clamp(b));

    out << rbyte << ", " << gbyte  << ", " << bbyte << '\n';
}
