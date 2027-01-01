#pragma once

#include <stb_image.h>

#include <cstdlib>
#include <iostream>
#include <cstdint>

class Image {
public:
    Image() {}
    Image(const char* filename) {
        auto filepath = std::string(ASSET_DIR) + filename;
        if (load(filepath)) return;
        
        filepath = std::string(ASSET_DIR) + "/" + filename;
        if (load(filepath)) return;

        std::cerr << "ERROR: Could not load image file! '" << filename << "'.\n";
    }
    ~Image() {
        delete[] bdata_;
        stbi_image_free(fdata_);
    }
    int width() const { return width_; }
    int height() const { return height_; }

    bool load(const std::string& filename) {
        int actual_channels;
        fdata_ = stbi_loadf(filename.c_str(), &width_, &height_, &actual_channels, channels_);
        if (!fdata_) return false;
        
        bytes_per_scanlines_ = width_ * channels_;
        convert_to_bytes();
        return true;
    }

    const std::uint8_t* pixel_data(int x, int y) const {
        // If no image loaded, return magenta
        static std::uint8_t magenta[] = { 255, 0, 255 };
        if (bdata_ == nullptr) return magenta;  

        x = clamp(x, 0, width_);
        y = clamp(y, 0, width_);
        return bdata_ + y*bytes_per_scanlines_ + x*channels_;
    }

private:
    const int       channels_ = 3;
    float           *fdata_ = nullptr;
    std::uint8_t    *bdata_ = nullptr;
    int             width_ {}, height_ {}; 
    int             bytes_per_scanlines_ {};

    static int clamp(int x, int low, int high) {
        if (x < low) return low;
        if (x > high) return high;
        return x;
    }
    void convert_to_bytes() {
        int total_bytes = width_ * height_ * channels_;
        bdata_ = new unsigned char[total_bytes];

        auto *bptr = bdata_;
        auto *fptr = fdata_;
        for (int i = 0; i < total_bytes; i++) {
            *bptr = float_to_byte(*fptr);
            bptr++;
            fptr++;
        }
    }
    std::uint8_t float_to_byte(float x) {
        if (x <= 0.0f) return 0;
        if (x >= 1.0f) return 255;
        return static_cast<int>(x * 256.0f);
    }
};
