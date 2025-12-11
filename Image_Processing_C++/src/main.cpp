#include <iostream>
#include <fstream>
#include <string>
#include "Tga.h"
#include "Blend.h"

// Function to save each channel to a separate file
void saveChannelToFile(const TgaImage& inputImage, const std::string& filename, char channel) {
    // Creating a new image with the same dimensions
    Image outImage(inputImage.img.width, inputImage.img.height);

    // Iterating through each pixel and isolating the specified channel
    for (int y = 0; y < inputImage.img.height; ++y) {
        for (int x = 0; x < inputImage.img.width; ++x) {
            const Pixel& inputPixel = inputImage.img.at(x, y);
            Pixel& outputPixel = outImage.at(x, y);

            // Modifying specific channels
            if (channel == 'r') {
                // Setting green and blue to red
                outputPixel.r = inputPixel.r;
                outputPixel.g = inputPixel.r;
                outputPixel.b = inputPixel.r;
            } else if (channel == 'g') {
                // Setting red and blue to green
                outputPixel.r = inputPixel.g;
                outputPixel.g = inputPixel.g;
                outputPixel.b = inputPixel.g;
            } else if (channel == 'b') {
                // Setting red and green to blue
                outputPixel.r = inputPixel.b;
                outputPixel.g = inputPixel.b;
                outputPixel.b = inputPixel.b;
            }
        }
    }

    // Output goes here
    writeTga(filename, outImage, inputImage.header);
    std::cout << "Wrote " << filename << "\n";
}

// Function to combine red, green, and blue channel images into one image
void combineChannelsToFile(const std::string& redFile, const std::string& greenFile, const std::string& blueFile, const std::string& outputFile) {
    // Loading the individual channel images
    TgaImage redImage = readTga(redFile);
    TgaImage greenImage = readTga(greenFile);
    TgaImage blueImage = readTga(blueFile);

    // Ensuring the images have the same dimensions
    if (redImage.img.width != greenImage.img.width || redImage.img.height != greenImage.img.height ||
        redImage.img.width != blueImage.img.width || redImage.img.height != blueImage.img.height) {
        std::cerr << "Image sizes differ for channel images\n";
        return;
        }

    // Create a new image for the combined result
    Image combinedImage(redImage.img.width, redImage.img.height);

    // Combining the channels into the new image
    for (int y = 0; y < redImage.img.height; ++y) {
        for (int x = 0; x < redImage.img.width; ++x) {
            Pixel& redPixel = redImage.img.at(x, y);
            Pixel& greenPixel = greenImage.img.at(x, y);
            Pixel& bluePixel = blueImage.img.at(x, y);
            Pixel& outputPixel = combinedImage.at(x, y);

            // Setting the red, green, and blue channels
            outputPixel.r = redPixel.r;
            outputPixel.g = greenPixel.g;
            outputPixel.b = bluePixel.b;
        }
    }

    // Output goes here
    writeTga(outputFile, combinedImage, redImage.header);
    std::cout << "Wrote " << outputFile << "\n";
}

// Function to rotate an image 180 degrees and flip it upside down
void rotate180AndFlip(const TgaImage& inputImage, const std::string& outputFile) {
    // Creating a new image with the same dimensions
    Image rotatedImage(inputImage.img.width, inputImage.img.height);

    // Iterating through each pixel in the input image
    for (int y = 0; y < inputImage.img.height; ++y) {
        for (int x = 0; x < inputImage.img.width; ++x) {
            // Getting the pixel from the original image
            const Pixel& inputPixel = inputImage.img.at(x, y);
            // Calculating the new pixel position after flipping and rotating
            Pixel& outputPixel = rotatedImage.at(inputImage.img.width - 1 - x, inputImage.img.height - 1 - y);

            // Setting pixel into a new position
            outputPixel = inputPixel;
        }
    }

    // Output goes here
    writeTga(outputFile, rotatedImage, inputImage.header);
    std::cout << "Wrote " << outputFile << "\n";
}

int runMilestone1() {
    try {
        // Task 1: Multiplying layer1.tga and pattern1.tga
        TgaImage top1 = readTga("input/layer1.tga");
        TgaImage bottom1 = readTga("input/pattern1.tga");

        if (top1.img.width != bottom1.img.width || top1.img.height != bottom1.img.height) {
            std::cerr << "Image sizes differ for Task 1\n";
            return 1;
        }

        // Multiplying through blending mode
        Image out1(top1.img.width, top1.img.height);
        for (int y = 0; y < top1.img.height; ++y) {
            for (int x = 0; x < top1.img.width; ++x) {
                out1.at(x, y) = multiply(top1.img.at(x, y), bottom1.img.at(x, y));
            }
        }

        // Output goes here
        writeTga("output/part1.tga", out1, top1.header);
        std::cout << "Wrote output/part1.tga\n";

        // Task 2: Subtracting layer2.tga from car.tga
        TgaImage top2 = readTga("input/car.tga");
        TgaImage bottom2 = readTga("input/layer2.tga");

        if (top2.img.width != bottom2.img.width || top2.img.height != bottom2.img.height) {
            std::cerr << "Image sizes differ for Task 2\n";
            return 1;
        }

        // Subtracting with blending mode
        Image out2(top2.img.width, top2.img.height);
        for (int y = 0; y < top2.img.height; ++y) {
            for (int x = 0; x < top2.img.width; ++x) {
                out2.at(x, y) = subtract(top2.img.at(x, y), bottom2.img.at(x, y));
            }
        }

        // Output goes here
        writeTga("output/part2.tga", out2, top2.header);
        std::cout << "Wrote output/part2.tga\n";

        // Task 3: Multiplying layer1.tga and pattern2.tga
        TgaImage top3 = readTga("input/layer1.tga");
        TgaImage bottom3 = readTga("input/pattern2.tga");

        if (top3.img.width != bottom3.img.width || top3.img.height != bottom3.img.height) {
            std::cerr << "Image sizes differ for Task 3\n";
            return 1;
        }

        // Multiplying with blending mode
        Image result3(top3.img.width, top3.img.height);
        for (int y = 0; y < top3.img.height; ++y) {
            for (int x = 0; x < top3.img.width; ++x) {
                result3.at(x, y) = multiply(top3.img.at(x, y), bottom3.img.at(x, y));
            }
        }

        // Loading text.tga to use it as the bottom layer for Screen blending
        TgaImage bottom4 = readTga("input/text.tga");

        if (result3.width != bottom4.img.width || result3.height != bottom4.img.height) {
            std::cerr << "Image sizes differ for Task 3\n";
            return 1;
        }

        // Screen with blending mode
        Image out3(result3.width, result3.height);
        for (int y = 0; y < result3.height; ++y) {
            for (int x = 0; x < result3.width; ++x) {
                out3.at(x, y) = screen(result3.at(x, y), bottom4.img.at(x, y));
            }
        }

        // Output goes here
        writeTga("output/part3.tga", out3, top3.header);
        std::cout << "Wrote output/part3.tga\n";

        // Task 4: Multiplying layer2.tga and circles.tga
        TgaImage top4 = readTga("input/layer2.tga");
        TgaImage bottom5 = readTga("input/circles.tga");

        if (top4.img.width != bottom5.img.width || top4.img.height != bottom5.img.height) {
            std::cerr << "Image sizes differ for Task 4\n";
            return 1;
        }

        // Multiplying with blending mode
        Image result4(top4.img.width, top4.img.height);
        for (int y = 0; y < top4.img.height; ++y) {
            for (int x = 0; x < top4.img.width; ++x) {
                result4.at(x, y) = multiply(top4.img.at(x, y), bottom5.img.at(x, y));
            }
        }

        // Loading pattern2.tga to use it as the bottom layer for Subtract blending
        TgaImage bottom6 = readTga("input/pattern2.tga");

        if (result4.width != bottom6.img.width || result4.height != bottom6.img.height) {
            std::cerr << "Image sizes differ for Task 4\n";
            return 1;
        }

        // Subtracting with blending mode
        Image out4(result4.width, result4.height);
        for (int y = 0; y < result4.height; ++y) {
            for (int x = 0; x < result4.width; ++x) {
                out4.at(x, y) = subtract(result4.at(x, y), bottom6.img.at(x, y));
            }
        }

        // Output goes here
        writeTga("output/part4.tga", out4, top4.header);
        std::cout << "Wrote output/part4.tga\n";

        // Task 5: Overlaying layer1.tga with pattern1.tga
        TgaImage top5 = readTga("input/layer1.tga");
        TgaImage bottom7 = readTga("input/pattern1.tga");

        if (top5.img.width != bottom7.img.width || top5.img.height != bottom7.img.height) {
            std::cerr << "Image sizes differ for Task 5\n";
            return 1;
        }

        // Overlaying with blending mode
        Image out5(top5.img.width, top5.img.height);
        for (int y = 0; y < top5.img.height; ++y) {
            for (int x = 0; x < top5.img.width; ++x) {
                out5.at(x, y) = overlay(top5.img.at(x, y), bottom7.img.at(x, y));
            }
        }

        // Output goes here
        writeTga("output/part5.tga", out5, top5.header);
        std::cout << "Wrote output/part5.tga\n";

        // Task 6: Adding 200 to the green channel of car.tga
        TgaImage carImage = readTga("input/car.tga");  // Load car.tga


        addGreenToCarImage(carImage, 200);

        // Output goes here
        writeTga("output/part6.tga", carImage.img, carImage.header);
        std::cout << "Wrote output/part6.tga\n";

        // Task 7: Modifying the red and blue channels
        for (int y = 0; y < carImage.img.height; ++y) {
            for (int x = 0; x < carImage.img.width; ++x) {
                Pixel& pixel = carImage.img.at(x, y);

                // Scaling the red channel by 4
                pixel.r = clampi(pixel.r * 4);

                // Setting the blue channel to 0
                pixel.b = 0;

                // Decreasing the green channel by 200
                pixel.g = clampi(pixel.g - 200);
            }
        }
        // Output goes here
        writeTga("output/part7.tga", carImage.img, carImage.header);
        std::cout << "Wrote output/part7.tga\n";

        // Task 8: Saving red, green, and blue channels to separate file
        saveChannelToFile(carImage, "output/part8_r.tga", 'r');
        saveChannelToFile(carImage, "output/part8_g.tga", 'g');
        saveChannelToFile(carImage, "output/part8_b.tga", 'b');

        // Task 9: Combining layer_red.tga, layer_green.tga, and layer_blue.tga into one image
        combineChannelsToFile("input/layer_red.tga", "input/layer_green.tga", "input/layer_blue.tga", "output/part9.tga");


        // Task 10: Loading text2.tga and rotating it 180 degrees
        TgaImage textImage = readTga("input/text2.tga");

        // Output goes here
        rotate180AndFlip(textImage, "output/part10.tga");

        return 0;

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 2;
    }
}

static bool endsWithTga(const std::string& s) {
    return s.size() >= 4 && s.compare(s.size() - 4, 4, ".tga") == 0;
}

static bool fileExists(const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    return static_cast<bool>(f);
}
// Fix: it should be Fall 2025
static void printHelp() {
    std::cout
        << "Project 2: Image Processing, Fall 2025\n\n"
        << "Usage:\n"
        << "\t./project2.out [output] [firstImage] [method] [...]\n";
}

// Function for parsing, make sure to use bool
static bool parseInt(const char* s, int& out) {
    if (!s || !*s) return false;
    char* end = nullptr;
    long v = std::strtol(s, &end, 10);
    if (*end != '\0') return false;
    out = static_cast<int>(v);
    return true;
}

// Validating a situation that an argument is a tga file
static bool validateFileArg(const char* s, bool mustExist,
                            const char* invalidMsg, const char* notExistMsg) {
    std::string name(s ? s : "");
    if (!endsWithTga(name)) {
        std::cout << invalidMsg << "\n";
        return false;
    }
    if (mustExist && !fileExists(name)) {
        std::cout << notExistMsg << "\n";
        return false;
    }
    return true;
}

static bool isTopOrigin(uint8_t desc) {
    return (desc & 0x20) != 0;
}

int main(int argc, char* argv[]) {
    // Showing help if no args or explicit
    if (argc == 1 || (argc == 2 && std::string(argv[1]) == "--help")) {
        printHelp();
        return 0;
    }

    if (argc == 2 && std::string(argv[1]) == "--run-m1") {
        return runMilestone1();
    }

    // Validating will go here
    if (argc < 3 || !endsWithTga(argv[1])) {
        std::cout << "Invalid file name.\n";
        return 0;
    }
    if (!endsWithTga(argv[2])) {
        std::cout << "Invalid file name.\n";
        return 0;
    }
    if (!fileExists(argv[2])) {
        std::cout << "File does not exist.\n";
        return 0;
    }
    // While loop start
    int i = 3;
    while (i < argc) {
        std::string method = argv[i++];

        if (method == "multiply" || method == "subtract" || method == "screen" || method == "overlay") {
            if (i >= argc) { std::cout << "Missing argument.\n"; return 0; }
            if (!validateFileArg(argv[i++], true,
                                 "Invalid argument, invalid file name.",
                                 "Invalid argument, file does not exist.")) return 0;
            continue;
        }
        // Fix: make it two argments
        if (method == "combine") {
            if (i >= argc) { std::cout << "Missing argument.\n"; return 0; }
            if (!validateFileArg(argv[i++], true,
                                 "Invalid argument, invalid file name.",
                                 "Invalid argument, file does not exist.")) return 0;
            if (i >= argc) { std::cout << "Missing argument.\n"; return 0; }
            if (!validateFileArg(argv[i++], true,
                                 "Invalid argument, invalid file name.",
                                 "Invalid argument, file does not exist.")) return 0;
            continue;
        }

        if (method == "flip" || method == "onlyred" || method == "onlygreen" || method == "onlyblue") {
            continue; // no extra args
        }

        if (method == "addred" || method == "addgreen" || method == "addblue" ||
            method == "scalered" || method == "scalegreen" || method == "scaleblue") {
            if (i >= argc) { std::cout << "Missing argument.\n"; return 0; }
            int amt;
            if (!parseInt(argv[i++], amt)) {
                std::cout << "Invalid argument, expected number.\n";
                return 0;
            }
            continue;
        }

        std::cout << "Invalid method name.\n";
        return 0;
    }
    // Executing the validated pipeline left-to-right
    const std::string outputPath = argv[1];
    const std::string firstImagePath = argv[2];

    TgaImage cur = readTga(firstImagePath);

    int j = 3;
    while (j < argc) {
        std::string method = argv[j++];
        // Don't forget all of the implementations
        if (method == "multiply" || method == "subtract" || method == "screen" || method == "overlay") {
            const char* otherPath = argv[j++];
            TgaImage other = readTga(otherPath);

            if (cur.img.width != other.img.width || cur.img.height != other.img.height) {
                std::cout << "Image sizes do not match.\n";
                return 0;
            }

            Image out(cur.img.width, cur.img.height);
            // Make sure to use aligning row orientation
            const bool curTop = isTopOrigin(cur.header.imageDescriptor);
            const bool otherTop = isTopOrigin(other.header.imageDescriptor);
            const bool flipOtherVert = (curTop != otherTop);

            // For loop start
            for (int y = 0; y < cur.img.height; ++y) {
                const int oy = flipOtherVert ? (other.img.height - 1 - y) : y;
                for (int x = 0; x < cur.img.width; ++x) {
                    const Pixel& top = cur.img.at(x, y);
                    const Pixel& bottom = other.img.at(x, oy);
                    if (method == "multiply") out.at(x, y) = multiply(top, bottom);
                    else if (method == "subtract") out.at(x, y) = subtract(top, bottom);
                    else if (method == "screen") out.at(x, y) = screen(top, bottom);
                    else out.at(x, y) = overlay(top, bottom);
                }
            }
            cur.img = std::move(out);
            continue;
        }
        // Flipping, make sure its horizontally AND vertically
        if (method == "flip") {
            Image out(cur.img.width, cur.img.height);
            for (int y = 0; y < cur.img.height; ++y) {
                for (int x = 0; x < cur.img.width; ++x) {
                    out.at(cur.img.width - 1 - x, cur.img.height - 1 - y) = cur.img.at(x, y);
                }
            }
            cur.img = std::move(out);
            continue;
        }
        // Need to use only here or will not work
        if (method == "onlyred" || method == "onlygreen" || method == "onlyblue") {
            Image out(cur.img.width, cur.img.height);
            for (int y = 0; y < cur.img.height; ++y) {
                for (int x = 0; x < cur.img.width; ++x) {
                    const Pixel& p = cur.img.at(x, y);
                    Pixel q{};
                    // Pixel is {b,g,r}
                    if (method == "onlyred")   q = Pixel{p.r, p.r, p.r};
                    if (method == "onlygreen") q = Pixel{p.g, p.g, p.g};
                    if (method == "onlyblue")  q = Pixel{p.b, p.b, p.b};
                    out.at(x, y) = q;
                }
            }
            cur.img = std::move(out);
            continue;
        }
        // Need to fix: the else if logic is not working as needed
        if (method == "addred" || method == "addgreen" || method == "addblue" ||
            method == "scalered" || method == "scalegreen" || method == "scaleblue") {
            int amt = std::stoi(argv[j++]); // already validated
            for (int y = 0; y < cur.img.height; ++y) {
                for (int x = 0; x < cur.img.width; ++x) {
                    Pixel& p = cur.img.at(x, y);
                    if (method == "addred")        p.r = clampi(static_cast<int>(p.r) + amt);
                    else if (method == "addgreen") p.g = clampi(static_cast<int>(p.g) + amt);
                    else if (method == "addblue")  p.b = clampi(static_cast<int>(p.b) + amt);
                    else if (method == "scalered")   p.r = clampi(static_cast<int>(p.r) * amt);
                    else if (method == "scalegreen") p.g = clampi(static_cast<int>(p.g) * amt);
                    else if (method == "scaleblue")  p.b = clampi(static_cast<int>(p.b) * amt);
                }
            }
            continue;
        }
        // Combining red, green, and blue into one image
        if (method == "combine") {
            const char* greenPath = argv[j++];
            const char* bluePath  = argv[j++];
            TgaImage g = readTga(greenPath);
            TgaImage b = readTga(bluePath);
            if (cur.img.width != g.img.width || cur.img.height != g.img.height ||
                cur.img.width != b.img.width || cur.img.height != b.img.height) {
                std::cout << "Image sizes do not match.\n";
                return 0;
            }
            Image out(cur.img.width, cur.img.height);
            for (int y = 0; y < cur.img.height; ++y) {
                for (int x = 0; x < cur.img.width; ++x) {
                    Pixel q{};
                    q.r = cur.img.at(x, y).r;
                    q.g = g.img.at(x, y).g;
                    q.b = b.img.at(x, y).b;
                    out.at(x, y) = q;
                }
            }
            cur.img = std::move(out);
            continue;
        }
    }
// Output will locate here
    writeTga(outputPath, cur.img, cur.header);
    return 0;
}
