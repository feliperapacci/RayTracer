#include <camera.h>
#include <interval.h>
#include <rayTracer.h>

#include <rObject.h>
#include <rObjectList.h>
#include <sphere.h>
#include <camera.h>


int main() {
    // Objects
    rObjectList objects;
    objects.add(std::make_shared<Sphere>(vec3(0.0f, 0.0f, -1.0f), 0.5f));
    objects.add(std::make_shared<Sphere>(vec3(0.0f, -100.5f, -1.0f), 100.0f));

    // Render
    Camera cam{};
    cam.setAspectRatio(16.0f / 9.0f);
    cam.setWidth(400);
    cam.setSampleRate(100);

    cam.render(objects);
}

