// #define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
// #define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#include <iostream>
#include <string>
#include "image.h"
#include "filter.h"

// Helper function to validate image loading
bool isValidImage(unsigned char* data) {
    return data != nullptr;
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cerr << "Usage:\n"
                  << "  For image: ./APImageFilters -i <input.png> [options...] <output.png>\n"
                  << "  For volume: ./APImageFilters -d <volume_dir> [options...] <output.png>\n";
        return 1;
    }

    std::string firstArg = argv[1];
    bool isImage = false;
    std::string inputPath;
    std::string outputFile = argv[argc - 1];

    if (firstArg == "-i" || firstArg == "--input") {
        if (argc < 4) {
            std::cerr << "Error: Missing input image after '-i'\n";
            return 1;
        }
        inputPath = argv[2];
        isImage = true;
    } else {
        std::cerr << "Error: First option must be '-i'.\n";
        return 1;
    }

    // Load image
    int width, height, channels;
    unsigned char* imageData = stbi_load(inputPath.c_str(), &width, &height, &channels, 0);
    if (!isValidImage(imageData)) {
        std::cerr << "Error loading image: " << inputPath << std::endl;
        return 1;
    }

    Image image(imageData, width, height, channels);
    Filter filter(image);

    // Parse filter options
    bool doGreyscale = false;
    bool doBrightness = false;
    int brightnessValue = 0;
    bool doBlur = false;
    std::string blurType;
    int kernelSize = 3;
    double sigma = 1.0;
    bool doEdge = false;
    std::string edgeType;
    bool doSharpen = false;
    bool doHistogram = false;

    for (int i = 3; i < (argc - 1); ++i) {
        std::string arg = argv[i];
        if (arg == "-g" || arg == "--greyscale") {
            doGreyscale = true;
        } else if ((arg == "-b" || arg == "--brightness") && i + 1 < (argc - 1)) {
            brightnessValue = std::stoi(argv[++i]);
            doBrightness = true;
        } else if ((arg == "-r" || arg == "--blur") && i + 1 < (argc - 1)) {
            blurType = argv[++i];
            doBlur = true;
            if (blurType == "Gaussian" && i + 2 < (argc - 1)) {
                kernelSize = std::stoi(argv[++i]);
                sigma = std::stod(argv[++i]);
            } else if ((blurType == "Box" || blurType == "Median") && i + 1 < (argc - 1)) {
                kernelSize = std::stoi(argv[++i]);
            }
        } else if ((arg == "-e" || arg == "--edge") && i + 1 < (argc - 1)) {
            edgeType = argv[++i];
            doEdge = true;
        } else if (arg == "-p" || arg == "--sharpen") {
            doSharpen = true;
        } else if (arg == "-h" || arg == "--histogram") {
            doHistogram = true;
        }
    }

    // Apply filters
    if (doGreyscale) {
        std::cout << "Applying greyscale" << std::endl;
        image = filter.grayscale();
    }
    if (doBrightness) {
        std::cout << "Applying brightness = " << brightnessValue << std::endl;
        image = filter.applyBrightness(brightnessValue);
    }
    if (doBlur) {
        std::cout << "Applying blur: " << blurType << std::endl;
        image = filter.applyBoxBlur(kernelSize); // Adjust based on filter.h
    }
    if (doEdge) {
        std::cout << "Applying edge detection: " << edgeType << std::endl;
        image = filter.applySobelFilter(); // Adjust based on available functions
    }
    if (doSharpen) {
        std::cout << "Applying sharpening" << std::endl;
        image = filter.applySharpening();
    }
    if (doHistogram) {
        std::cout << "Applying histogram equalization" << std::endl;
        image = filter.applyHistogramEqualization();
    }

    // Save the output image
    if (!stbi_write_png(outputFile.c_str(), image.getWidth(), image.getHeight(), image.getChannels(), image.getData(), image.getWidth() * image.getChannels())) {
        std::cerr << "Error writing output image: " << outputFile << std::endl;
        stbi_image_free(imageData);
        return 1;
    }

    std::cout << "Wrote output image: " << outputFile << std::endl;
    stbi_image_free(imageData);
    return 0;
}