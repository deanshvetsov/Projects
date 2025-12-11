#include "Tga.h"
#include <fstream>
#include <stdexcept>

static void fail(const std::string& msg) { throw std::runtime_error(msg); }

TgaImage readTga(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) fail("Cannot open: " + path);

    TgaHeader hdr{};
    in.read(reinterpret_cast<char*>(&hdr), sizeof(hdr));
    if (!in) fail("Failed reading TGA header: " + path);

    // Validating so that the TGA file will be uncompressed true-color with 24 bits per pixel
    if (hdr.colorMapType != 0)          fail("Color-mapped TGA not supported: " + path);
    if (hdr.dataTypeCode != 2)          fail("Only uncompressed true-color (type 2) supported: " + path);
    if (hdr.bitsPerPixel != 24)         fail("Only 24-bit TGA supported: " + path);

    // Skipping the image ID field if it will exist
    if (hdr.idLength) in.seekg(hdr.idLength, std::ios::cur);

    TgaImage ti;
    ti.header = hdr;
    ti.img = Image(hdr.width, hdr.height);

    const size_t bytes = static_cast<size_t>(ti.img.width) * ti.img.height * 3;
    in.read(reinterpret_cast<char*>(ti.img.data.data()), static_cast<std::streamsize>(bytes));
    if (!in) fail("Failed reading pixel data: " + path);

    return ti;
}

void writeTga(const std::string& path, const Image& img, const TgaHeader& srcHeader) {
    std::ofstream out(path, std::ios::binary);
    if (!out) fail("Cannot write: " + path);

    // Starting with the source header to preserve style
    TgaHeader hdr = srcHeader;
    hdr.idLength      = 0;
    hdr.colorMapType  = 0;
    hdr.dataTypeCode  = 2;
    hdr.colorMapOrigin = 0;
    hdr.colorMapLength = 0;
    hdr.colorMapDepth  = 0;
    hdr.width         = static_cast<uint16_t>(img.width);
    hdr.height        = static_cast<uint16_t>(img.height);
    hdr.bitsPerPixel  = 24;

    // Writing the header information to the TGA file
    out.write(reinterpret_cast<const char*>(&hdr), sizeof(hdr));


    const size_t bytes = static_cast<size_t>(img.width) * img.height * 3;
    out.write(reinterpret_cast<const char*>(img.data.data()),
              static_cast<std::streamsize>(bytes));

    if (!out) fail("Failed writing TGA: " + path);
}