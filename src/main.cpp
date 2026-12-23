#include <vec3.h>
#include <color.h>

#include <iostream>

constexpr int SCR_HEIGHT = 256;
constexpr int SCR_WIDTH = 256;

int main() {
    std::cout << "P3\n" << SCR_HEIGHT << ' ' << SCR_WIDTH << "\n255\n";

    for (int y = 0; y < SCR_HEIGHT; y++) {
        std::cerr << "\rScanline remaining: " << (SCR_HEIGHT - y) << " (" << (int) (y/(float)SCR_HEIGHT * 100) << "%)\n";
        for (int x = 0; x < SCR_WIDTH; x++) {
            auto r = double(x) / (SCR_WIDTH - 1);
            auto g = double(y) / (SCR_HEIGHT- 1);
            auto b = 1.0 - r - g;
            b = (b > 0.0 ? b : 0.0);

            vec3 pixel = vec3(r, g, b);
            write_color(std::cout, pixel);
        }
    }
}

