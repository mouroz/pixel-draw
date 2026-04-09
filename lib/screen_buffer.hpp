#pragma once

#include <vector>
#include <cstdint>

#include "rgba.hpp"

struct pixelBufferRGBA {
    static constexpr int W = 64;
    static constexpr int H = 64;
    
    const int width = W;
    const int height = H;
    std::vector<uint8_t> data_;

    pixelBufferRGBA(int w, int h)
        : width(w), height(h), data_(w * h * 4) {}

    uint8_t& operator[](int i) { return data_[i]; }
    const uint8_t& operator[](int i) const { return data_[i]; }

    inline uint8_t* pixel(int x, int y) {
        return &data_[(y * width + x) * 4];
    }

    inline const uint8_t* pixel(int x, int y) const {
        return &data_[(y * width + x) * 4];
    }

    int size() const { return data_.size(); }

    uint8_t* data() { return data_.data(); }
    const uint8_t* data() const { return data_.data(); }

    void paint(int x, int y, RGBA color) {
        int index = (y * width + x) * 4;
            
        data_[index + 0] = color.r; 
        data_[index + 1] = color.g; 
        data_[index + 2] = color.b; 
        data_[index + 3] = color.a; 
    }

    bool in_bounds(int x, int y) {
        return x < width && y < height; 
    }
};
