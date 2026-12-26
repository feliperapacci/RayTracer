#include <rayTracer.h>

#include <rObject.h>
#include <rObjectList.h>
#include <sphere.h>
#include <camera.h>
#include <material.h>

#include <chrono>


int main() {
    // Materials
    auto mat_ground = std::make_shared<Lambertian>(vec3(0.8f, 0.8f, 0.0f));
    auto mat_center = std::make_shared<Lambertian>(vec3(0.1f, 0.2f, 0.5f));
    auto mat_left   = std::make_shared<Dielectric>(1.50f);
    auto mat_right  = std::make_shared<Metal>(vec3(0.8f, 0.6f, 0.2f), 1.0f);

    // Objects
    rObjectList objects;
    objects.add(std::make_shared<Sphere>(vec3(0.0f, -100.5f, -1.0f), 100.0f, mat_ground));
    objects.add(std::make_shared<Sphere>(vec3(0.0f, 0.0f, -1.2f), 0.5f, mat_center));
    objects.add(std::make_shared<Sphere>(vec3(-1.0f, 0.0f, -1.0f), 0.5f, mat_left));
    objects.add(std::make_shared<Sphere>(vec3(1.0f, 0.0f, -1.0f), 0.5f, mat_right));



    // Render
    Camera cam{};
    cam.setAspectRatio(16.0f / 9.0f);
    cam.setWidth(500);
    cam.setSampleRate(8);
    cam.setDepth(8);

    auto start = std::chrono::steady_clock::now();
    cam.render(objects);
    auto end = std::chrono::steady_clock::now ();
    
    auto elapsed_ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    std::cerr << "Elapsed: " << elapsed_ms.count() << " ms\n";
}

