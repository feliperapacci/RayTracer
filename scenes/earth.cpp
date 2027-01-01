#include <scenes.h>

void earth_scene(rObjectList& objects) {
    auto earth_texture = std::make_shared<ImageTexture>("earthmap.jpg");
    auto earth_surface = std::make_shared<Lambertian>(earth_texture);
    auto globe = std::make_shared<Sphere>(vec3(0, 0, 0), 2, earth_surface);
    objects = rObjectList(globe);
}

void earth_camera(Camera& cam) {
    cam.setAspectRatio(16.0f / 9.0f);
    cam.setWidth(400);
    cam.setSampleRate(100);
    cam.setDepth(20);

    cam.setFov(20.0f);
    cam.setEye(vec3(0, 0, 12));
    cam.setTarget(vec3(0, 0, 0));
    cam.setUp(vec3(0, 1, 0));

    cam.setDefocusAngle(0.0f);
}
