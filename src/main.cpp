#include <rayTracer.h>

#include <rObject.h>
#include <rObjectList.h>
#include <sphere.h>
#include <camera.h>
#include <material.h>
#include <bvh.h>
#include <stopwatch.h>

int main() {
    rObjectList objects;

    auto ground_material = std::make_shared<Lambertian>(vec3(0.5f, 0.5f, 0.5f));
    objects.add(std::make_shared<Sphere>(vec3(0.0f, -1000.0f, 0.0f), 1000, ground_material));

    for (int a = -11; a < 11; a++) {
        for (int b = -11; b < 11; b++) {
            auto choose_mat = random_float();
            vec3 center(a + 0.9*random_float(), 0.2, b + 0.9 * random_float());

            if ((center - vec3(4, 0.2, 0)).length() > 0.9) {
                std::shared_ptr<Material> sphere_material;

                if (choose_mat < 0.8) {
                    // diffuse
                    auto albedo = vec3::random(0.5, 1);
                    sphere_material = std::make_shared<Lambertian>(albedo);
                    objects.add(std::make_shared<Sphere>(center, 0.2, sphere_material));
                }
                else if (choose_mat < 0.95) {
                    // metal
                    auto albedo = vec3::random(0.5, 1);
                    auto fuzz = random_float(0, 0.5);
                    sphere_material = std::make_shared<Metal>(albedo, fuzz);
                    objects.add(std::make_shared<Sphere>(center, 0.2, sphere_material));
                }
                else {
                    // glass
                    sphere_material = std::make_shared<Dielectric>(1.5f);
                    objects.add(std::make_shared<Sphere>(center, 0.2, sphere_material));
                }
            }
        }
    }

    auto material1 = std::make_shared<Dielectric>(1.5);
    objects.add(std::make_shared<Sphere>(vec3(0, 1, 0), 1.0, material1));

    auto material2 = std::make_shared<Lambertian>(vec3(0.4, 0.2, 0.1));
    objects.add(std::make_shared<Sphere>(vec3(-4, 1, 0), 1.0, material2));

    auto material3 = std::make_shared<Metal>(vec3(0.7, 0.6, 0.5), 0.0);
    objects.add(std::make_shared<Sphere>(vec3(4, 1, 0), 1.0, material3));

    rObjectList bvhObj = rObjectList(std::make_shared<BVHnode>(objects));

    // Render
    Camera cam{};
    cam.setAspectRatio(16.0f / 9.0f);
    cam.setWidth(400);
    cam.setSampleRate(25);
    cam.setDepth(10);

    cam.setFov(20.0f);
    cam.setEye(vec3(13, 2, 3));
    cam.setTarget(vec3(0, 0, 0));
    cam.setUp(vec3(0, 1, 0));

    cam.setDefocusAngle(0.6f);
    cam.setFocusDist(10.0f);

    // Timer
    Stopwatch stopwatch{};

    stopwatch.start();
    cam.render(objects);
    stopwatch.stop();
    stopwatch.print(std::cerr, "Raw Elapsed: ");

    stopwatch.start();
    cam.render(bvhObj);
    stopwatch.stop();
    stopwatch.print(std::cerr, "BVH Elapsed: ");
}

