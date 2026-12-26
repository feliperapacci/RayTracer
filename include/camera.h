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

    // Immutable / Dependent on mutable
    int scr_height_;
    vec3 center_;
    vec3 pixel00_;   // Upper left pixel
    vec3 pixel_dx_;  // Offset to pixel to the right
    vec3 pixel_dy_;  // Offset to pixel below
    float sample_factor_;   // How much one sample contributes to the pixel

    void initialize() {
        scr_height_ = (int)(scr_width_ / aspect_ratio_);
        scr_height_ = (scr_height_ < 1) ? 1 : scr_height_;
        center_ = vec3(0.0f, 0.0f, 0.0f);
        sample_factor_ = 1.0f / samples_per_pixel_;

        // Viewport calculations
        float focal_length = 1.0f;
        float vp_height = 2.0f;
        float vp_width = vp_height * (float(scr_width_)/scr_height_);
        auto vp_x = vec3(vp_width, 0.0f, 0.0f);
        auto vp_y = vec3(0.0f, -vp_height, 0.0f);

        // Get pixel deltas
        pixel_dx_ = vp_x / (float)scr_width_;
        pixel_dy_ = vp_y / (float)scr_height_;

        // Get upper left pixel
        auto vp_upper_left = center_ - vec3(0.0f, 0.0f, focal_length) - vp_x / 2.0f - vp_y / 2.0f;
        pixel00_ = vp_upper_left + 0.5f * (pixel_dx_ + pixel_dy_);
    }

    vec3 rayTrace(const Ray& ray, const rObjectList& objects, int depth) const {
        if (depth <= 0) return vec3(0.0f);

        HitRecord record{};

        // Hits Something
        if (objects.testHits(ray, Interval(1e-4, INF), record)) {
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
        return Ray(center_, pixel_sample - center_);
    }

};
