#include <rayTracer.h>

#include <rObject.h>
#include <rObjectList.h>
#include <sphere.h>
#include <camera.h>
#include <material.h>
#include <bvh.h>
#include <texture.h>

#include <stopwatch.h>
#include <scenes.h>

int main() {
    rObjectList objects;
    quads_scene(objects);
    
    Camera cam{};
    quads_camera(cam);

    Stopwatch stopwatch{};
    stopwatch.start();
    cam.render(objects);
    stopwatch.stop();

    stopwatch.print(std::cerr, "Elapsed: ");
}

