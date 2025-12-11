#pragma once
#include "Image.h"
#include "Tga.h"
#include <cstdint>

inline uint8_t clampi(int v) {
    if (v < 0)   return 0;
    if (v > 255) return 255;
    return static_cast<uint8_t>(v);
}

// Multiply blend
Pixel multiply(const Pixel& top, const Pixel& bottom);

// Subtract blend
Pixel subtract(const Pixel& top, const Pixel& bottom);

// Screen blend
Pixel screen(const Pixel& top, const Pixel& bottom);

// Overlay blend
Pixel overlay(const Pixel& top, const Pixel& bottom);

// Adding a specified amount to the green channel for each pixel from the image
void addGreenToCarImage(TgaImage& image, int valueToAdd);