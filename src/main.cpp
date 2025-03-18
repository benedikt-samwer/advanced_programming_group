#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#include <iostream>
#include <string>
#include <vector>
#include <cstring>
#include <algorithm>

// Helper: clamp int to [0..255]
inline unsigned char clampToByte(int x) {
    return static_cast<unsigned char>(std::max(0, std::min(255, x)));
}

int main(int argc, char* argv[]) {
    // 1) Check we have at least 3 args:
    //    e.g. "./APImageFilters -i input.png output.png"
    //    or   "./APImageFilters -d volume output.png"
    if (argc < 3) {
        std::cerr << "Usage:\n"
                  << "  For image: ./APImageFilters -i <input.png> [options...] <output.png>\n"
                  << "  For volume: ./APImageFilters -d <volume_dir> [options...] <output.png>\n";
        return 1;
    }

    // 2) Identify first argument: must be -i or -d
    std::string firstArg = argv[1];
    bool isImage = false;
    bool isVolume = false;

    std::string inputImagePath;
    std::string volumePath;

    if (firstArg == "-i" || firstArg == "--input") {
        // Next argument is input image
        if (argc < 4) {
            std::cerr << "Error: Missing input image after '-i'\n";
            return 1;
        }
        inputImagePath = argv[2];
        isImage = true;
    }
    else if (firstArg == "-d" || firstArg == "--dir") {
        // Next argument is volume path
        if (argc < 4) {
            std::cerr << "Error: Missing volume directory after '-d'\n";
            return 1;
        }
        volumePath = argv[2];
        isVolume = true;
    }
    else {
        std::cerr << "Error: First option must be '-i' or '-d'.\n";
        return 1;
    }

    // 3) The last argument is the output file
    //    e.g. "output.png" or "output.jpg"
    std::string outputFile = argv[argc - 1];
    if (outputFile.size() < 4) {
        std::cerr << "Error: Output file must end with '.png' or '.jpg'\n";
        return 1;
    }
    // Basic check for extension
    {
        std::string ext = outputFile.substr(outputFile.size() - 4);
        if (!(ext == ".png" || ext == ".jpg")) {
            std::cerr << "Error: Output file must end with '.png' or '.jpg'\n";
            return 1;
        }
    }

    // 4) Now parse all remaining arguments between the first set and the last set
    //    e.g. from argv[3..(argc-2)]
    int i = 3; // start after the first 2, or the first 2 for volume
    if (isVolume) {
        i = 3; // firstArg = -d, secondArg = volumePath, start from argv[3]
    }

    // Common flags for image filters
    bool doGreyscale       = false;
    bool doBrightness      = false;
    int  brightnessValue   = 0;
    bool doHistogram       = false;
    std::string histogramType;
    bool doBlur            = false;
    std::string blurType;
    int kernelSize         = 3;
    double sigma           = 1.0;
    bool doEdge            = false;
    std::string edgeType;
    bool doSharpen         = false;
    bool doSaltPepper      = false;
    double saltPepperAmt   = 0.0;  // e.g. 5 -> 5%
    bool doThreshold       = false;
    int  thresholdValue    = 128;
    std::string thresholdColor = "HSV";

    // Volume flags
    int  firstIdx          = -1;
    int  lastIdx           = -1;
    std::string extension  = "png";

    // Volume-specific filters
    bool doVolumeBlur      = false;
    std::string volBlurType;
    int  volKernelSize     = 3;
    double volSigma        = 1.0;

    // Volume processing
    bool doSlice           = false;
    std::string slicePlane;
    int sliceConstant      = 0;
    bool doProjection      = false;
    std::string projectionType;

    // Parse arguments in [3..(argc-2)]
    for (; i < (argc - 1); ++i) {
        std::string arg = argv[i];

        // IMAGE FILTERS
        if (arg == "-g" || arg == "--greyscale") {
            doGreyscale = true;
        }
        else if ((arg == "-b" || arg == "--brightness") && i + 1 < (argc - 1)) {
            brightnessValue = std::stoi(argv[++i]);
            doBrightness = true;
        }
        else if ((arg == "-h" || arg == "--histogram") && i + 1 < (argc - 1)) {
            histogramType = argv[++i]; // e.g. HSV or HSL
            doHistogram = true;
        }
        else if ((arg == "-r" || arg == "--blur") && i + 1 < (argc - 1)) {
            // e.g. "Gaussian", "Box", "Median"
            std::string btype = argv[++i];
            if (isImage) {
                blurType = btype;
                doBlur = true;
                if (btype == "Gaussian") {
                    // expect size + stdev
                    if (i + 2 < (argc - 1)) {
                        kernelSize = std::stoi(argv[++i]);
                        sigma = std::stod(argv[++i]);
                    }
                }
                else if (btype == "Box" || btype == "Median") {
                    // just size
                    if (i + 1 < (argc - 1)) {
                        kernelSize = std::stoi(argv[++i]);
                    }
                }
            } else {
                // This is a volume blur
                volBlurType = btype;
                doVolumeBlur = true;
                if (btype == "Gaussian") {
                    if (i + 2 < (argc - 1)) {
                        volKernelSize = std::stoi(argv[++i]);
                        volSigma      = std::stod(argv[++i]);
                    }
                }
                else if (btype == "Box" || btype == "Median") {
                    if (i + 1 < (argc - 1)) {
                        volKernelSize = std::stoi(argv[++i]);
                    }
                }
            }
        }
        else if ((arg == "-e" || arg == "--edge") && i + 1 < (argc - 1)) {
            edgeType = argv[++i]; // e.g. "Sobel", "Prewitt"
            doEdge = true;
        }
        else if (arg == "-p" || arg == "--sharpen") {
            if (isVolume) {
                // For volume: -p <type> => projection
                if (i + 1 < (argc - 1)) {
                    projectionType = argv[++i];
                    doProjection = true;
                }
            }
            else {
                // For image: -p => Laplacian sharpening
                doSharpen = true;
            }
        }
        else if ((arg == "-n" || arg == "--saltpepper") && i + 1 < (argc - 1)) {
            saltPepperAmt = std::stod(argv[++i]);
            doSaltPepper = true;
        }
        else if ((arg == "-t" || arg == "--threshold") && i + 2 < (argc - 1)) {
            thresholdValue = std::stoi(argv[++i]);     // e.g. 128
            thresholdColor = argv[++i];                // e.g. HSV or HSL
            doThreshold = true;
        }

        // VOLUME-SPECIFIC
        else if ((arg == "-f" || arg == "--first") && i + 1 < (argc - 1)) {
            firstIdx = std::stoi(argv[++i]);
        }
        else if ((arg == "-l" || arg == "--last") && i + 1 < (argc - 1)) {
            lastIdx = std::stoi(argv[++i]);
        }
        else if ((arg == "-x" || arg == "--extension") && i + 1 < (argc - 1)) {
            extension = argv[++i];
        }
        else if ((arg == "-s" || arg == "--slice") && i + 2 < (argc - 1)) {
            slicePlane = argv[++i];       // e.g. "XZ"
            sliceConstant = std::stoi(argv[++i]); // e.g. 16
            doSlice = true;
        }
        else if ((arg == "--projection") && i + 1 < (argc - 1)) {
            projectionType = argv[++i]; // e.g. "MIP"
            doProjection = true;
        }
        else {
            // Unknown or leftover argument (should not happen).
            // Possibly more advanced logic could handle unexpected flags.
            std::cerr << "Warning: Unrecognized argument: " << arg << std::endl;
        }
    }

    // ========== PROCESS IMAGE ==========
    if (isImage) {
        // 1) Load the image
        int w, h, c;
        unsigned char* data = stbi_load(inputImagePath.c_str(), &w, &h, &c, 0);
        if (!data) {
            std::cerr << "Error loading image: " << inputImagePath << std::endl;
            return 1;
        }
        std::cout << "Loaded image: " << inputImagePath
                  << " (" << w << "x" << h << ", " << c << " channels)\n";

        // 2) Apply filters in the order specified
        //    For simplicity, the code below just does naive transformations in place
        //    but you would typically wrap in Filter class, e.g.:
        //      Image img(data,w,h,c); Filter f(img); Image out = f.applySomething(...);

        int size = w * h * c;

        // Brightness
        if (doBrightness) {
            std::cout << "Applying brightness = " << brightnessValue << std::endl;
            for (int idx = 0; idx < size; idx++) {
                int newVal = data[idx] + brightnessValue;
                data[idx] = clampToByte(newVal);
            }
        }
        // Greyscale
        if (doGreyscale && c >= 3) {
            std::cout << "Applying greyscale" << std::endl;
            for (int px = 0; px < w*h; px++) {
                int r = data[px*c + 0];
                int g = data[px*c + 1];
                int b = data[px*c + 2];
                int gray = (r + g + b) / 3;
                data[px*c + 0] = clampToByte(gray);
                data[px*c + 1] = clampToByte(gray);
                data[px*c + 2] = clampToByte(gray);
            }
        }
        // Histogram
        if (doHistogram) {
            std::cout << "Applying histogram equalization in " << histogramType << std::endl;
            // TODO
        }
        // Blur
        if (doBlur) {
            std::cout << "Applying blur: " << blurType
                      << ", kernel=" << kernelSize << ", sigma=" << sigma << std::endl;
            // TODO
        }
        // Edge detection
        if (doEdge) {
            std::cout << "Applying edge detection: " << edgeType << std::endl;
            // TODO
        }
        // Laplacian Sharpen
        if (doSharpen) {
            std::cout << "Applying laplacian sharpening" << std::endl;
            // TODO
        }
        // Salt & Pepper
        if (doSaltPepper) {
            std::cout << "Applying salt & pepper noise: " << saltPepperAmt << "%" << std::endl;
            int totalPixels = w*h;
            int noiseCount = static_cast<int>(totalPixels * (saltPepperAmt/100.0));
            srand((unsigned)time(NULL));
            for (int n = 0; n < noiseCount; n++) {
                int px = rand() % totalPixels;
                unsigned char val = (rand() % 2 == 0) ? 0 : 255;
                for (int cc = 0; cc < c; cc++) {
                    data[px*c + cc] = val;
                }
            }
        }
        // Threshold
        if (doThreshold) {
            std::cout << "Applying threshold: " << thresholdValue
                      << " in " << thresholdColor << std::endl;
            // TODO
        }

        // 3) Save final
        if (!stbi_write_png(outputFile.c_str(), w, h, c, data, w*c)) {
            std::cerr << "Error writing output image: " << outputFile << std::endl;
            stbi_image_free(data);
            return 1;
        }
        std::cout << "Wrote output image: " << outputFile << std::endl;
        stbi_image_free(data);
    }

    // ========== PROCESS VOLUME ==========
    if (isVolume) {
        std::cout << "Reading volume from: " << volumePath << std::endl;
        std::cout << "First index = " << firstIdx << ", Last index = " << lastIdx
                  << ", extension = ." << extension << std::endl;

        // 1) (Optional) Load volume slices, store them, maybe in a "Volume" object.
        // 2) If doVolumeBlur, apply blur to entire 3D volume
        if (doVolumeBlur) {
            std::cout << "Applying volume blur: " << volBlurType
                      << ", kernel=" << volKernelSize << ", sigma=" << volSigma << std::endl;
            // TODO
        }
        // 3) Then do slice or projection
        if (doSlice) {
            std::cout << "Slicing plane " << slicePlane << " at " << sliceConstant << std::endl;
            // Create 2D image from that slice
            // Then stbi_write_png(outputFile.c_str(), sliceWidth, sliceHeight, channels, sliceData, sliceWidth*channels)
        }
        else if (doProjection) {
            std::cout << "Applying projection: " << projectionType << std::endl;
            // create 2D projection from the volume
        }
        else {
            std::cout << "Warning: No slice or projection specified, so nothing to output." << std::endl;
        }
        // If you generate a 2D image from slicing or projection, write it to 'outputFile'
        // e.g. stbi_write_png(outputFile.c_str(), w, h, channels, data2d, w*channels);
    }

    return 0;
}
//