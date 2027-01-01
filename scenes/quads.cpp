#include <scenes.h>

void quads_scene(rObjectList &objects) {
    objects = rObjectList();

    // Materials
    auto left_red       = std::make_shared<Lambertian>(vec3(1.0, 0.2, 0.2));
    auto back_green     = std::make_shared<Lambertian>(vec3(0.2, 1.0, 0.2));
    auto right_blue     = std::make_shared<Lambertian>(vec3(0.2, 0.2, 1.0));
    auto upper_orange   = std::make_shared<Lambertian>(vec3(1.0, 0.5, 0.0));
    auto lower_teal     = std::make_shared<Lambertian>(vec3(0.2, 0.8, 0.8));

    // Quads
    objects.add(std::make_shared<Quad>(vec3(-3,-2, 5), vec3(0, 0,-4), vec3(0, 4, 0), left_red));
    objects.add(std::make_shared<Quad>(vec3(-2,-2, 0), vec3(4, 0, 0), vec3(0, 4, 0), back_green));
    objects.add(std::make_shared<Quad>(vec3( 3,-2, 1), vec3(0, 0, 4), vec3(0, 4, 0), right_blue));
    objects.add(std::make_shared<Quad>(vec3(-2, 3, 1), vec3(4, 0, 0), vec3(0, 0, 4), upper_orange));
    objects.add(std::make_shared<Quad>(vec3(-2,-3, 5), vec3(4, 0, 0), vec3(0, 0,-4), lower_teal));
}

void quads_camera(Camera &cam) {
    cam.setAspectRatio(1.0f);
    cam.setWidth(250);
    cam.setSampleRate(10);
    cam.setDepth(10);

    cam.setFov(80);
    cam.setEye(vec3(0, 0, 9));
    cam.setTarget(vec3(0, 0, 0));
    cam.setUp(vec3(0, 1, 0));

    cam.setDefocusAngle(0);
}
