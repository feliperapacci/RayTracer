#pragma once

#include <rayTracer.h>
#include <image_loader.h>

class Texture {
public:
    virtual ~Texture() = default;
    virtual vec3 value(float u, float v, const vec3& p) const = 0;
};

class SolidColor : public Texture {
public:
    SolidColor(const vec3& albedo) : albedo_(albedo) {}
    SolidColor(float r, float g, float b) : SolidColor(vec3(r, g, b)) {}
    
    vec3 value(float u, float v, const vec3& p) const override {
        return albedo_;
    }

private:
    vec3 albedo_;
};

class CheckerTexture : public Texture {
public:
    CheckerTexture(float scale, std::shared_ptr<Texture> even, std::shared_ptr<Texture> odd)
        : inv_scale_(1.0f / scale), even_(even), odd_(odd) {}

    CheckerTexture(float scale, const vec3& c1, const vec3& c2)
        : inv_scale_(1.0f / scale), even_(std::make_shared<SolidColor>(c1)), odd_(std::make_shared<SolidColor>(c2)) {}

    vec3 value(float u, float v, const vec3& p) const override {
        auto xInt = int(std::floorf(inv_scale_ * p.x));
        auto yInt = int(std::floorf(inv_scale_ * p.y));
        auto zInt = int(std::floorf(inv_scale_ * p.z));

        bool isEven = (xInt + yInt + zInt) % 2 == 0;

        return isEven ? even_->value(u, v, p) : odd_->value(u, v, p);
    } 
    
private:
    float inv_scale_;
    std::shared_ptr<Texture> even_, odd_;

};

class ImageTexture : public Texture {
public:
    ImageTexture(const char* filename) : image_(filename) {}

    vec3 value(float u, float v, const vec3& p) const override {
        // No data...
        if (image_.height() <= 0 || image_.width() <= 0) return vec3(0, 1, 1);  

        u = Interval(0, 1).clamp(u);
        v = 1.0f - Interval(0, 1).clamp(v); // Flip image, stb loads it upside down

        auto i = int(u * image_.width());
        auto j = int(v * image_.height());
        auto pixel = image_.pixel_data(i, j);
    
        float color_scale = 1.0f / 255.0f;     
        return color_scale * vec3(pixel[0], pixel[1], pixel[2]);
    }

private:
    Image image_;
};
