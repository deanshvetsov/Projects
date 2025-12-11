#pragma once
#include <string>
#include <cstdint>
#include "Image.h"

// TGA Header
#pragma pack(push, 1)
struct TgaHeader {
    uint8_t  idLength;
    uint8_t  colorMapType;
    uint8_t  dataTypeCode;
    uint16_t colorMapOrigin;
    uint16_t colorMapLength;
    uint8_t  colorMapDepth;
    uint16_t xOrigin;
    uint16_t yOrigin;
    uint16_t width;
    uint16_t height;
    uint8_t  bitsPerPixel;
    uint8_t  imageDescriptor;
};
#pragma pack(pop)

// Structure to bundle the header and the image data together
struct TgaImage {
    Image     img;
    TgaHeader header;
};

// Reading 24 bit with uncompressed TGA
TgaImage readTga(const std::string& path);


void writeTga(const std::string& path, const Image& img, const TgaHeader& srcHeader);
