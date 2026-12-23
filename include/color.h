#pragma once

#include <vec3.h>

#include <iostream>


void write_color(std::ostream& out, const vec3& pixel_color) {
    // From [0, 1] to [0, 255]
    int r = (int)(pixel_color.x * 255.999);
    int g = (int)(pixel_color.y * 255.999);
    int b = (int)(pixel_color.z * 255.999);

    out << r << ", " << g << ", " << b << '\n';
}
