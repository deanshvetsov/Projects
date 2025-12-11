#include "Blend.h"
#include "Tga.h"
#include <cmath>

static inline uint8_t mulc(uint8_t a, uint8_t b) {
    const float af = a / 255.0f;
    const float bf = b / 255.0f;
    const int v = static_cast<int>(af * bf * 255.0f + 0.5f);
    return clampi(v);
}

// Multiply blend
Pixel multiply(const Pixel& top, const Pixel& bottom) {
    Pixel out;
    out.b = clampi(static_cast<int>(round((top.b / 255.0) * (bottom.b / 255.0) * 255.0)));
    out.g = clampi(static_cast<int>(round((top.g / 255.0) * (bottom.g / 255.0) * 255.0)));
    out.r = clampi(static_cast<int>(round((top.r / 255.0) * (bottom.r / 255.0) * 255.0)));
    return out;
}


// Subtract blend
Pixel subtract(const Pixel& top, const Pixel& bottom) {
    Pixel out;
    out.r = clampi(top.r - bottom.r);
    out.g = clampi(top.g - bottom.g);
    out.b = clampi(top.b - bottom.b);
    return out;
}

// Screen blend
Pixel screen(const Pixel& top, const Pixel& bottom) {
    Pixel out;
    out.r = clampi(static_cast<int>(round(255 - ((255 - top.r) * (255 - bottom.r)) / 255.0)));
    out.g = clampi(static_cast<int>(round(255 - ((255 - top.g) * (255 - bottom.g)) / 255.0)));
    out.b = clampi(static_cast<int>(round(255 - ((255 - top.b) * (255 - bottom.b)) / 255.0)));
    return out;
}

// Overlay blend
Pixel overlay(const Pixel& top, const Pixel& bottom) {
    Pixel out;

    // Converting top and bottom values to normalized range
    float np1_r = top.r / 255.0f;
    float np1_g = top.g / 255.0f;
    float np1_b = top.b / 255.0f;
    float np2_r = bottom.r / 255.0f;
    float np2_g = bottom.g / 255.0f;
    float np2_b = bottom.b / 255.0f;

    // Applying the overlay blending formula for each channel with rounding
    if (np2_r <= 0.5f) {
        out.r = static_cast<uint8_t>(std::round(2 * np1_r * np2_r * 255));
    } else {
        out.r = static_cast<uint8_t>(std::round(255 - 2 * (1 - np1_r) * (1 - np2_r) * 255));
    }

    if (np2_g <= 0.5f) {
        out.g = static_cast<uint8_t>(std::round(2 * np1_g * np2_g * 255));
    } else {
        out.g = static_cast<uint8_t>(std::round(255 - 2 * (1 - np1_g) * (1 - np2_g) * 255));
    }

    if (np2_b <= 0.5f) {
        out.b = static_cast<uint8_t>(std::round(2 * np1_b * np2_b * 255));
    } else {
        out.b = static_cast<uint8_t>(std::round(255 - 2 * (1 - np1_b) * (1 - np2_b) * 255));
    }


    out.r = clampi(out.r);
    out.g = clampi(out.g);
    out.b = clampi(out.b);

    return out;
}

// Adding 200 to the green channel of car.tga
void addGreenToCarImage(TgaImage& image, int valueToAdd) {
    for (int y = 0; y < image.img.height; ++y) {
        for (int x = 0; x < image.img.width; ++x) {
            Pixel& pixel = image.img.at(x, y);


            pixel.g = clampi(pixel.g + valueToAdd);
        }
    }
}