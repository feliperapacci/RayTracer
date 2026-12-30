#pragma once

#include <rayTracer.h>
#include <rObjectList.h>
#include <material.h>

class Camera {
public:
    Camera() = default;

    void setAspectRatio(float ratio) { aspect_ratio_ = ratio; }
    void setWidth(int width) { scr_width_ = width; }
    void setSampleRate(int samples) { samples_per_pixel_ = samples; }
    void setDepth(int depth) { max_depth_ = depth; }

    void setFov(float fov) { yfov_ = fov; }
    void setEye(vec3 eye) { eye_ = eye; }
    void setTarget(vec3 target) { lookAt_ = target; }
    void setUp(vec3 up) { up_ = up; }
    void setDefocusAngle(float angle) { defocus_angle_ = angle; }
    void setFocusDist(float dist) { focus_dist_ = dist; }


    void render(const  rObjectList& objects) {
        initialize();

        std::cout << "P3\n" << scr_width_ << ' ' << scr_height_ << "\n255\n";
        for (int y = 0; y < scr_height_; y++) {
            std::cerr << "\r\033[2KScanline remaining: " << (scr_height_- y) << " (" << (int) (y/(float)scr_height_* 100) << "%)";
            for (int x = 0; x < scr_width_; x++) {
                auto pixel_color = vec3(0.0f);
                for (int i = 0; i < samples_per_pixel_; i++) {
                    auto ray = get_ray(x, y);
                    pixel_color += (rayTrace(ray, objects, max_depth_));
                }
                pixel_color *= sample_factor_;

                write_color(std::cout, pixel_color);
            }
        }
        std::cerr << "\r\033[2KRender Complete.\n";
    }

private:
    // Mutable
    float aspect_ratio_ = 1.0f;
    int scr_width_ = 100;
    int samples_per_pixel_ = 8;
    int max_depth_ = 10;

    float yfov_ = 90.0f;
    vec3 eye_ = vec3(0.0f, 0.0f, 0.0f);
    vec3 lookAt_ = vec3(0.0f, 0.0f, -1.0f);
    vec3 up_ = vec3(0.0f, 1.0f, 0.0f);

    float defocus_angle_ = 0;
    float focus_dist_ = 10;

    // Immutable / Dependent on mutable
    int scr_height_;
    vec3 center_;
    vec3 pixel00_;   // Upper left pixel
    vec3 pixel_dx_;  // Offset to pixel to the right
    vec3 pixel_dy_;  // Offset to pixel below
    float sample_factor_;   // How much one sample contributes to the pixel
    vec3 x_, y_, z_;
    vec3 defocus_disk_x_;
    vec3 defocus_disk_y_;

    void initialize() {
        scr_height_ = (int)(scr_width_ / aspect_ratio_);
        scr_height_ = (scr_height_ < 1) ? 1 : scr_height_;
        center_ = eye_;
        sample_factor_ = 1.0f / samples_per_pixel_;

        // Viewport calculations
        float h = std::tan(radians(yfov_ / 2));
        float vp_height = 2 * h * focus_dist_;
        float vp_width = vp_height * (float(scr_width_)/scr_height_);

        // Get basis
        z_ = normalize(eye_ - lookAt_);
        x_ = normalize(cross(up_, z_));
        y_ = cross(z_, x_);

        // Get vectors that travel right and down across screen
        vec3 vp_x = vp_width * x_;
        vec3 vp_y = vp_height * -y_;

        // Get pixel deltas
        pixel_dx_ = vp_x / (float)scr_width_;
        pixel_dy_ = vp_y / (float)scr_height_;

        // Get upper left pixel
        auto vp_upper_left = center_ - (focus_dist_ * z_) - vp_x / 2.0f - vp_y / 2.0f;
        pixel00_ = vp_upper_left + 0.5f * (pixel_dx_ + pixel_dy_);

        // Get defocus disk basis
        auto defocus_radius = focus_dist_ * std::tan(radians(defocus_angle_/2));
        defocus_disk_x_ = x_ * defocus_radius;
        defocus_disk_y_ = y_ * defocus_radius;
    }

    vec3 rayTrace(const Ray& ray, const rObjectList& objects, int depth) const {
        if (depth <= 0) return vec3(0.0f);

        HitRecord record{};

        // Hits Something
        if (objects.testHit(ray, Interval(0.01, INF), record)) {

            // Scattering (Reflection)
            Ray scattered;
            vec3 attenuation;
            if (record.material->scatter(ray, record, attenuation, scattered))
                return attenuation * rayTrace(scattered, objects, depth - 1);
            return vec3(0.0f);
        }

        // Hits nothing
        float a = 0.5f * (ray.direction().y + 1.0f);
        return (1.0f-a)*vec3(1.0f, 1.0f, 1.0f) + a*vec3(0.5f, 0.7f, 1.0f);
    }

    Ray get_ray(int x, int y) const {
        auto offset = vec3(random_float(-0.5f, 0.5f), random_float(-0.5f, 0.5f), 0.0f);
        auto pixel_sample = pixel00_ + (x + offset.x)*pixel_dx_ + (y + offset.y)*pixel_dy_;

        auto ray_origin = (defocus_angle_ <= 0) ? center_ : defocus_disk_sample();
        auto ray_direction = pixel_sample - ray_origin;
        auto ray_time = random_float();

        return Ray(ray_origin, ray_direction, ray_time);
    }

    vec3 defocus_disk_sample() const {
        auto p = random_in_unit_disk();
        return center_ + p.x * defocus_disk_x_ + p.y * defocus_disk_y_;
    }

};
