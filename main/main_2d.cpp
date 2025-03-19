#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <filesystem>

#include "stb_image.h"
#include "stb_image_write.h"
#include "image.h"
#include "filter.h"

namespace fs = std::filesystem;

std::string getImagePath(const std::string& input) {
    if (fs::exists(input)) return input;
    std::string parentImagesPath = "../Images/" + input;
    if (fs::exists(parentImagesPath)) return parentImagesPath;
    std::string imagesPath = "Images/" + input;
    if (fs::exists(imagesPath)) return imagesPath;
    return "";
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

    // Flags and parameters
    bool doGreyscale = false, doBrightness = false, doHistogram = false, doThreshold = false;
    bool doSaltPepper = false, doBlur = false, doEdge = false, doSharpen = false;
    int brightnessValue = 0, thresholdValue = 128, blurKernelSize = 3;
    double saltPepperAmt = 0.0, blurSigma = 1.0;
    std::string thresholdColorSpace = "HSV", blurType = "", edgeType = "";

    // Parse arguments
    int i = 3;
    while (i < argc - 1) {
        std::string arg = argv[i];
        if (arg == "-g" || arg == "--greyscale") { doGreyscale = true; i++; }
        else if (arg == "-b" || arg == "--brightness") {
            if (i + 1 < argc - 1) { brightnessValue = std::stoi(argv[++i]); doBrightness = true; i++; }
            else { std::cerr << "Error: " << arg << " requires value\n"; return 1; }
        }
        else if (arg == "-h" || arg == "--histogram") { doHistogram = true; i += (i + 1 < argc - 1 && argv[i + 1][0] != '-') ? 2 : 1; }

        else if (arg == "-t" || arg == "--threshold") {
            if (i + 1 < argc - 1) {
                thresholdValue = std::stoi(argv[i + 1]);
                doThreshold = true;
                if (i + 2 < argc - 1 && argv[i + 2][0] != '-' && argv[i + 2] != outputFile) {
                    thresholdColorSpace = argv[i + 2];
                    i += 3;
                } else {
                    i += 2;
                }
            } else {
                std::cerr << "Error: " << arg << " requires a value\n";
                return 1;
            }
        }

        else if (arg == "-n" || arg == "--saltpepper" || arg == "-s") {
            if (i + 1 < argc - 1) {
                saltPepperAmt = std::stod(argv[i + 1]);
                doSaltPepper = true;
                i += 2;
            } else {
                std::cerr << "Error: " << arg << " requires a noise amount\n";
                return 1;
            }
        }
        else if (arg == "-r" || arg == "--blur") {
            if (i + 1 < argc - 1) {
                blurType = argv[++i];
                if (blurType == "Gaussian" && i + 2 < argc - 1) {
                    blurKernelSize = std::stoi(argv[++i]);
                    blurSigma = std::stod(argv[++i]);
                    doBlur = true; i++;
                } else if ((blurType == "Box" || blurType == "Median") && i + 1 < argc - 1) {
                    blurKernelSize = std::stoi(argv[++i]);
                    doBlur = true; i++;
                } else { std::cerr << "Error: Invalid blur parameters\n"; return 1; }
            } else { std::cerr << "Error: " << arg << " requires type\n"; return 1; }
        }
        else if (arg == "-e" || arg == "--edge") {
            if (i + 1 < argc - 1) { edgeType = argv[++i]; doEdge = true; i++; }
            else { std::cerr << "Error: " << arg << " requires type\n"; return 1; }
        }
        else if (arg == "-p" || arg == "--sharpen") { doSharpen = true; i++; }
        else { std::cerr << "Error: Unknown option " << arg << "\n"; return 1; }
    }

    // Load image
    int width, height, channels;
    unsigned char* data = stbi_load(inputPath.c_str(), &width, &height, &channels, 0);
    if (!data) {
        std::cerr << "Error loading image: " << inputPath << "\n";
        return 1;
    }

    Image image(data, width, height, channels);
    Filter filter(image);
    Image processedImage = image; // Initial copy

    if (doBrightness) {
        processedImage = filter.applyBrightness(brightnessValue);
        filter = Filter(processedImage); // reinitialize filter with updated image
    }
    if (doGreyscale) {
        processedImage = filter.grayscale();
        filter = Filter(processedImage); // update filter with greyscaled image
    }
    if (doHistogram) {
        processedImage = filter.applyHistogramEqualization();
        filter = Filter(processedImage);
    }
    if (doThreshold) {
        processedImage = filter.applyThresholding(thresholdValue, thresholdColorSpace);
        filter = Filter(processedImage);
    }
    if (doSaltPepper) {
        processedImage = filter.applySaltPepperNoise(saltPepperAmt);
        filter = Filter(processedImage);
    }
    if (doBlur) {
        if (blurType == "Gaussian")
            processedImage = filter.applyGaussianBlur(blurKernelSize, blurSigma);
        else if (blurType == "Box")
            processedImage = filter.applyBoxBlur(blurKernelSize);
        else if (blurType == "Median")
            processedImage = filter.applyMedianBlur(blurKernelSize);
        filter = Filter(processedImage);
    }
    if (doEdge) {
        std::string edgeTypeLower = edgeType;
        std::transform(edgeTypeLower.begin(), edgeTypeLower.end(), edgeTypeLower.begin(), ::tolower);
        if (edgeTypeLower == "sobel")
            processedImage = filter.applySobelFilter();
        else if (edgeTypeLower == "prewitt")
            processedImage = filter.applyPrewittFilter();
        else if (edgeTypeLower == "scharr")
            processedImage = filter.applyScharrFilter();
        else if (edgeTypeLower == "robertscross")
            processedImage = filter.applyRobertsCrossFilter();
        else {
            std::cerr << "Error: Unsupported edge type '" << edgeType << "'\n";
            stbi_image_free(data);
            return 1;
        }
        filter = Filter(processedImage);
    }
    if (doSharpen) {
        processedImage = filter.applySharpening();
        filter = Filter(processedImage);
    }

    // Save output
    int stride = processedImage.getWidth() * processedImage.getChannels();
    if (!stbi_write_png(outputFile.c_str(), processedImage.getWidth(), processedImage.getHeight(), 
                        processedImage.getChannels(), processedImage.getData(), stride)) {
        std::cerr << "Error writing output image: " << outputFile << "\n";
        stbi_image_free(data);
        return 1;
    }

    std::cout << "Wrote output image: " << outputFile << "\n";
    stbi_image_free(data);
    return 0;
}