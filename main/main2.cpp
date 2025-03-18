why are these failing now, eventhough in the previous implementation (below) it worked?
      Start 18: ThresholdHSV128
18/36 Test #18: ThresholdHSV128 ..................***Failed    0.01 sec
      Start 19: ThresholdHSL64
19/36 Test #19: ThresholdHSL64 ...................***Failed    0.01 sec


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

    bool doGreyscale = false;
    bool doBrightness = false;
    int brightnessValue = 0;
    bool doHistogram = false;
    bool doThreshold = false;
    int thresholdValue = 128;
    std::string thresholdColorSpace = "HSV";
    bool doSaltPepper = false;
    double saltPepperAmt = 0.0;
    bool doBlur = false;
    std::string blurType = "";
    int blurKernelSize = 3;
    double blurSigma = 1.0;
    bool doEdge = false;
    std::string edgeType = "";
    bool doSharpen = false;

    int i = 3;
    while (i < argc - 1) {
        std::string arg = argv[i];

        if (arg == "-g" || arg == "--greyscale") {
            doGreyscale = true;
            i++;
        }
        else if (arg == "-b" || arg == "--brightness") {
            if (i + 1 < argc - 1) {
                brightnessValue = std::stoi(argv[i + 1]);
                doBrightness = true;
                i += 2;
            } else {
                std::cerr << "Error: " << arg << " requires an integer argument\n";
                return 1;
            }
        }
        else if (arg == "-h" || arg == "--histogram") {
            doHistogram = true;
            if (i + 1 < argc - 1 && argv[i + 1][0] != '-' && argv[i + 1] != outputFile) {
                i += 2; // Skip optional color space argument since it's not used
            } else {
                i++;
            }
        }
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
                blurType = argv[i + 1];
                if (blurType == "Gaussian") {
                    if (i + 3 < argc - 1) {
                        blurKernelSize = std::stoi(argv[i + 2]);
                        blurSigma = std::stod(argv[i + 3]);
                        doBlur = true;
                        i += 4;
                    } else {
                        std::cerr << "Error: Gaussian blur requires kernel size and sigma\n";
                        return 1;
                    }
                }
                else if (blurType == "Box" || blurType == "Median") {
                    if (i + 2 < argc - 1) {
                        blurKernelSize = std::stoi(argv[i + 2]);
                        doBlur = true;
                        i += 3;
                    } else {
                        std::cerr << "Error: " << blurType << " blur requires kernel size\n";
                        return 1;
                    }
                }
                else {
                    std::cerr << "Error: Unknown blur type " << blurType << "\n";
                    return 1;
                }
            } else {
                std::cerr << "Error: " << arg << " requires a blur type\n";
                return 1;
            }
        }
        else if (arg == "-e" || arg == "--edge") {
            if (i + 1 < argc - 1) {
                edgeType = argv[i + 1];
                doEdge = true;
                i += 2;
            } else {
                std::cerr << "Error: " << arg << " requires an edge detection type\n";
                return 1;
            }
        }
        else if (arg == "-p" || arg == "--sharpen") {
            doSharpen = true;
            i++;
        }
        else {
            std::cerr << "Error: Unknown option " << arg << "\n";
            return 1;
        }
    }

    int w, h, c;
    unsigned char* data = stbi_load(inputPath.c_str(), &w, &h, &c, 0);
    if (!data) {
        std::cerr << "Error loading image: " << inputPath << "\n";
        return 1;
    }

    Image image(data, w, h, c);
    Filter filter(image);
    Image processedImage = image;

    if (doBrightness) {
        std::cout << "Applying brightness: " << brightnessValue << "\n";
        processedImage = filter.applyBrightness(brightnessValue);
    }
    if (doGreyscale) {
        std::cout << "Applying grayscale\n";
        processedImage = filter.grayscale();
    }
    if (doHistogram) {
        std::cout << "Applying histogram equalization\n";
        processedImage = filter.applyHistogramEqualization(); // No color space parameter
    }
    if (doThreshold) {
        std::cout << "Applying thresholding: " << thresholdValue << " in " << thresholdColorSpace << "\n";
        processedImage = filter.applyThresholding(thresholdValue, thresholdColorSpace);
    }
    if (doSaltPepper) {
        std::cout << "Applying salt and pepper noise: " << saltPepperAmt << " %\n";
        processedImage = filter.applySaltPepperNoise(saltPepperAmt);
    }
    if (doBlur) {
        if (blurType == "Gaussian") {
            std::cout << "Applying Gaussian blur: Kernel=" << blurKernelSize << ", Sigma=" << blurSigma << "\n";
            processedImage = filter.applyGaussianBlur(blurKernelSize, blurSigma);
        }
        else if (blurType == "Box") {
            std::cout << "Applying Box blur: Kernel=" << blurKernelSize << "\n";
            // Assuming applyBoxBlur exists; adjust if named differently
            processedImage = filter.applyBoxBlur(blurKernelSize);
        }
        else if (blurType == "Median") {
            std::cout << "Applying Median blur: Kernel=" << blurKernelSize << "\n";
            // Assuming applyMedianBlur exists; adjust if named differently
            processedImage = filter.applyMedianBlur(blurKernelSize);
        }
    }
    if (doEdge) {
        std::cout << "Edge detection (" << edgeType << ") not implemented yet\n";
        // Placeholder: No applyEdgeDetection method exists
        // You’d need to implement this in Filter class, e.g.:
        // processedImage = filter.applyEdgeDetection(edgeType);
    }
    if (doSharpen) {
        std::cout << "Applying sharpen\n";
        processedImage = filter.applySharpening(); // Corrected to applySharpening
    }

    if (!stbi_write_png(outputFile.c_str(), w, h, c, processedImage.getData(), w * c)) {
        std::cerr << "Error writing output image: " << outputFile << "\n";
        stbi_image_free(data);
        return 1;
    }

    std::cout << "Wrote output image: " << outputFile << "\n";
    stbi_image_free(data);
    return 0;
}