#pragma once
#include <vector>
#include <cstdint>


struct Pixel {
    uint8_t b, g, r;
};

class Image {
public:
    int width = 0, height = 0;
    std::vector<Pixel> data;

    Image() = default;

    // Constructor to initialize image with specific height and width
    Image(int w, int h) : width(w), height(h) {
        data.resize(static_cast<long long>(w) * static_cast<long long>(h));
    }
    // Accessor used for non-constant image
    Pixel& at(int x, int y) {
        int idx = y * width + x;
        return data[idx];
    }
    // Accessor used for constant image
    const Pixel& at(int x, int y) const {
        int idx = y * width + x;
        return data[idx];
    }
};