#include <rayTracer.h>

#include <rObject.h>
#include <rObjectList.h>
#include <sphere.h>
#include <camera.h>

#include <chrono>


int main() {
    // Objects
    rObjectList objects;
    objects.add(std::make_shared<Sphere>(vec3(0.0f, 0.0f, -1.0f), 0.5f));
    objects.add(std::make_shared<Sphere>(vec3(0.0f, -100.5f, -1.0f), 100.0f));

    // Render
    Camera cam{};
    cam.setAspectRatio(16.0f / 9.0f);
    cam.setWidth(500);
    cam.setSampleRate(8);
    cam.setDepth(5);

    auto start = std::chrono::steady_clock::now();
    cam.render(objects);
    auto end = std::chrono::steady_clock::now ();
    
    auto elapsed_ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    std::cerr << "Elapsed: " << elapsed_ms.count() << " ms\n";
}

