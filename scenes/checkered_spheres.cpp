#include <scenes.h>

void checkered_spheres_scene(rObjectList& objects) {
    objects = rObjectList();

    auto checker = std::make_shared<CheckerTexture>(0.32, vec3(.2, .3, .1), vec3(.9, .9, .9));

    objects.add(std::make_shared<Sphere>(vec3(0, -10, 0), 10, std::make_shared<Lambertian>(checker)));    
    objects.add(std::make_shared<Sphere>(vec3(0, 10, 0), 10, std::make_shared<Lambertian>(checker)));    
}

void checkered_spheres_camera(Camera &cam) {
    cam.setAspectRatio(16.0f / 9.0f);
    cam.setWidth(400);
    cam.setSampleRate(100);
    cam.setDepth(35);

    cam.setFov(20);
    cam.setEye(vec3(13, 2, 3));
    cam.setTarget(vec3(0, 0, 0));
    cam.setUp(vec3(0, 1, 0));
    
    cam.setDefocusAngle(0);
}
