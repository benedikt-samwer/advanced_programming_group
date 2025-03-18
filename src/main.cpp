#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"
#include "filter.h"

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <filesystem>

namespace fs = std::filesystem;

std::string getImagePath(const std::string& input) {
    if (fs::exists(input)) return input;
    std::string parentImagesPath = "../Images/" + input;
    if (fs::exists(parentImagesPath)) return parentImagesPath;
    std::string imagesPath = "Images/" + input;
    if (fs::exists(imagesPath)) return imagesPath;
    return "";
}

inline unsigned char clampToByte(int x) {
    return static_cast<unsigned char>(std::max(0, std::min(255, x)));
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cerr << "Usage:\n"
                  << "  ./APImageFilters -i <input.png> [options...] <output.png>\n";
        return 1;
    }

    std::string inputPath = getImagePath(argv[2]);
    if (inputPath.empty()) {
        std::cerr << "Error: File '" << argv[2] << "' not found.\n";
        return 1;
    }
    
    std::string outputFile = argv[argc - 1];
    
    bool doGreyscale = false, doBrightness = false, doHistogram = false, doThreshold = false;
    bool doSaltPepper = false, doBlur = false;
    int brightnessValue = 0, thresholdValue = 128, blurKernelSize = 3;
    double saltPepperAmt = 0.0, blurSigma = 1.0;

    for (int i = 3; i < (argc - 1); ++i) {
        std::string arg = argv[i];
        if (arg == "-g") doGreyscale = true;
        else if (arg == "-b" && i + 1 < (argc - 1)) brightnessValue = std::stoi(argv[++i]), doBrightness = true;
        else if (arg == "-h") doHistogram = true;
        else if (arg == "-t" && i + 1 < (argc - 1)) thresholdValue = std::stoi(argv[++i]), doThreshold = true;
        else if (arg == "-n" && i + 1 < (argc - 1)) saltPepperAmt = std::stod(argv[++i]), doSaltPepper = true;
        else if (arg == "-r" && i + 2 < (argc - 1)) {
            blurKernelSize = std::stoi(argv[++i]);
            blurSigma = std::stod(argv[++i]);
            doBlur = true;
        }
    }

    int w, h, c;
    unsigned char* data = stbi_load(inputPath.c_str(), &w, &h, &c, 0);
    if (!data) {
        std::cerr << "Error loading image: " << inputPath << std::endl;
        return 1;
    }

    Image image(data, w, h, c);
    Filter filter(image);
    Image processedImage = image;

    if (doBrightness) {
        std::cout << "Applying brightness: " << brightnessValue << std::endl;
        processedImage = filter.applyBrightness(brightnessValue);
    }
    if (doGreyscale) {
        std::cout << "Applying grayscale" << std::endl;
        processedImage = Filter(processedImage).grayscale();
    }
    if (doHistogram) {
        std::cout << "Applying histogram equalization" << std::endl;
        processedImage = Filter(processedImage).applyHistogramEqualization();
    }
    if (doThreshold) {
        std::cout << "Applying thresholding: " << thresholdValue << std::endl;
        processedImage = Filter(processedImage).applyThresholding(thresholdValue, "HSV");
    }
    if (doSaltPepper) {
        std::cout << "Applying salt and pepper noise: " << saltPepperAmt << " %" << std::endl;
        processedImage = Filter(processedImage).applySaltPepperNoise(saltPepperAmt);
    }
    if (doBlur) {
        std::cout << "Applying Gaussian blur: Kernel=" << blurKernelSize << ", Sigma=" << blurSigma << std::endl;
        processedImage = Filter(processedImage).applyGaussianBlur(blurKernelSize, blurSigma);
    }

    if (!stbi_write_png(outputFile.c_str(), w, h, c, processedImage.getData(), w * c)) {
        std::cerr << "Error writing output image: " << outputFile << std::endl;
        stbi_image_free(data);
        return 1;
    }

    std::cout << "Wrote output image: " << outputFile << std::endl;
    stbi_image_free(data);
    return 0;
}
//