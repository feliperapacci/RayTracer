#include <rayTracer.h>

#include <rObject.h>
#include <rObjectList.h>
#include <sphere.h>
#include <camera.h>
#include <material.h>

#include <chrono>


int main() {
    float R = std::cos(PI / 4);
    // Materials
    auto material_ground = std::make_shared<Lambertian>(vec3(0.8, 0.8, 0.0));
    auto material_center = std::make_shared<Lambertian>(vec3(0.1, 0.2, 0.5));
    auto material_left   = std::make_shared<Dielectric>(1.50);
    auto material_bubble = std::make_shared<Dielectric>(1.00 / 1.50);
    auto material_right  = std::make_shared<Metal>(vec3(0.8, 0.6, 0.2), 1.0);

    // Objects
    rObjectList objects;
    objects.add(std::make_shared<Sphere>(vec3( 0.0, -100.5, -1.0), 100.0, material_ground));
    objects.add(std::make_shared<Sphere>(vec3( 0.0,    0.0, -1.2),   0.5, material_center));
    objects.add(std::make_shared<Sphere>(vec3(-1.0,    0.0, -1.0),   0.5, material_left));
    objects.add(std::make_shared<Sphere>(vec3(-1.0,    0.0, -1.0),   0.4, material_bubble));
    objects.add(std::make_shared<Sphere>(vec3( 1.0,    0.0, -1.0),   0.5, material_right));


    // Render
    Camera cam{};
    cam.setAspectRatio(16.0f / 9.0f);
    cam.setWidth(600);
    cam.setSampleRate(8);
    cam.setDepth(10);

    cam.setFov(20.0f);
    cam.setEye(vec3(-2, 2, 1));
    cam.setTarget(vec3(0, 0, -1));
    cam.setUp(vec3(0, 1, 0));

    cam.setDefocusAngle(10.0f);
    cam.setFocusDist(3.4);

    auto start = std::chrono::steady_clock::now();
    cam.render(objects);
    auto end = std::chrono::steady_clock::now ();
    
    auto elapsed_ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    std::cerr << "Elapsed: " << elapsed_ms.count() << " ms\n";
}

