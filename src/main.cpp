#include "interval.h"
#include <rayTracer.h>

#include <rObject.h>
#include <rObjectList.h>
#include <sphere.h>

// Screen
constexpr float aspect_ratio = 16.0f / 9.0f;
constexpr int SCR_WIDTH = 854;
constexpr int SCR_HEIGHT = (int)(SCR_WIDTH / aspect_ratio);

// Camera
constexpr float FOCAL_LENGTH = 1.0f;
constexpr float VIEWPORT_HEIGHT = 2.0f;
constexpr float VIEWPORT_WIDTH = VIEWPORT_HEIGHT * (float)(SCR_WIDTH)/SCR_HEIGHT;
constexpr auto CAM_CENTER = vec3(0.0f, 0.0f, 0.0f);

// Vectors across viewport edges and their normals
constexpr auto VIEWPORT_X = vec3(VIEWPORT_WIDTH, 0.0f, 0.0f);
constexpr auto VIEWPORT_Y = vec3(0.0f, -VIEWPORT_HEIGHT, 0.0f);
const auto DELTA_X = VIEWPORT_X / (float)SCR_WIDTH;
const auto DELTA_Y = VIEWPORT_Y / (float)SCR_HEIGHT;

// Upper Left Pixel
// ----------------
// Get VP_UPPER_LEFT by starting in camera origin, moving towards viewport, then towards upper left corner 
const vec3 VP_UPPER_LEFT = CAM_CENTER - vec3(0.0f, 0.0f, FOCAL_LENGTH) - VIEWPORT_X/2.0f - VIEWPORT_Y/2.0f;
// Then, get the first pixel by shifting right and down by half a pixel
const vec3 PIXEL00 = VP_UPPER_LEFT + 0.5f * (DELTA_X + DELTA_Y);

vec3 rayTrace(const Ray& ray, rObjectList &objects) {
    HitRecord record{};
    if (objects.testHits(ray, Interval(1e-4, INF), record)) {
        return 0.5 * (record.normal + vec3(1,1,1));
        // return dot(record.normal, -ray.direction()) * vec3(0.8f, 0.2f, 0.1f); 
    }
     
    float a = 0.5f * (ray.direction().y + 1.0f);
    return (1.0f-a)*vec3(1.0f, 1.0f, 1.0f) + a*vec3(0.5f, 0.7f, 1.0f);
}

int main() {
    // Objects
    rObjectList objects;
    objects.add(std::make_shared<Sphere>(vec3(0.0f, 0.0f, -1.0f), 0.5f));
    objects.add(std::make_shared<Sphere>(vec3(0.0f, -100.5f, -1.0f), 100.0f));

    // Render
    std::cout << "P3\n" << SCR_WIDTH << ' ' << SCR_HEIGHT << "\n255\n";

    for (int y = 0; y < SCR_HEIGHT; y++) {
        std::cerr << "\rScanline remaining: " << (SCR_HEIGHT - y) << " (" << (int) (y/(float)SCR_HEIGHT * 100) << "%)\n";
        for (int x = 0; x < SCR_WIDTH; x++) {
            vec3 this_pixel = PIXEL00 + x*DELTA_X + y*DELTA_Y;
            vec3 ray_dir = normalize(this_pixel- CAM_CENTER);   // * Optimization potential: SIMD square roots *
            Ray r(CAM_CENTER, ray_dir);

            vec3 pixel_color = rayTrace(r, objects);
            write_color(std::cout, pixel_color);
        }
    }
}

