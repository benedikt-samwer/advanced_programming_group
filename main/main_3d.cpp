//#define STB_IMAGE_IMPLEMENTATION
//#include "stb_image.h"
//#define STB_IMAGE_WRITE_IMPLEMENTATION
//#include "stb_image_write.h"

#include <iostream>
#include <string>
#include <algorithm>
#include "volume.h"
#include "projection.h"
#include "filter3d.h"
#include "stb_image.h"
#include "stb_image_write.h"
#include "image.h"
#include "filter.h"

int main(int argc, char* argv[]) {
    if (argc < 4) {
        std::cerr << "Usage:\n"
                  << "  ./APImageFilters -d <volume_directory> [options...] <output.png>\n"
                  << "Options:\n"
                  << "  -r/--blur <filterType> <kernelSize> [sigma]  (3D filtering: Gaussian requires sigma, Median does not)\n"
                  << "  -s/--slice <plane> <constant>                  (Slice options: XZ or YZ)\n"
                  << "  -p/--projection <type>                         (Projection types: MIP, MinIP, meanAIP, medianAIP)\n"
                  << "  -f/--first <index>  -l/--last <index>           (Optional volume indices)\n";
        return 1;
    }

    std::string volumePath = argv[2]; // Use -d for directory
    std::string outputFile = argv[argc - 1];

    int firstIndex = -1, lastIndex = -1;
    std::string projectionType;
    std::string slicePlane;
    int sliceConstant = 0;
    bool doSlice = false;

    // 3D filtering variables
    bool do3DFilter = false;
    std::string filterType3D;
    int filterKernelSize = 0;
    double filterSigma = 0.0; // Only used for Gaussian

    // Parse command-line arguments for volume processing
    for (int i = 3; i < (argc - 1); ++i) {
        std::string arg = argv[i];

        if ((arg == "--first" || arg == "-f") && i + 1 < (argc - 1)) {
            firstIndex = std::stoi(argv[++i]);
        } else if ((arg == "--last" || arg == "-l") && i + 1 < (argc - 1)) {
            lastIndex = std::stoi(argv[++i]);
        } else if ((arg == "-p" || arg == "--projection") && i + 1 < (argc - 1)) {
            projectionType = argv[++i];
        } else if ((arg == "-s" || arg == "--slice") && i + 2 < (argc - 1)) {
            slicePlane = argv[++i];
            sliceConstant = std::stoi(argv[++i]);
            doSlice = true;
        } else if (arg == "-r" || arg == "--blur") {
            if (i + 1 < (argc - 1)) {
                filterType3D = argv[++i];
                std::string filterTypeLower = filterType3D;
                std::transform(filterTypeLower.begin(), filterTypeLower.end(), filterTypeLower.begin(), ::tolower);
                if (filterTypeLower == "gaussian") {
                    if (i + 2 < (argc - 1)) {
                        filterKernelSize = std::stoi(argv[++i]);
                        filterSigma = std::stod(argv[++i]);
                        do3DFilter = true;
                    } else {
                        std::cerr << "Error: Gaussian filter requires kernel size and sigma.\n";
                        return 1;
                    }
                } else if (filterTypeLower == "median") {
                    if (i + 1 < (argc - 1)) {
                        filterKernelSize = std::stoi(argv[++i]);
                        do3DFilter = true;
                    } else {
                        std::cerr << "Error: Median filter requires kernel size.\n";
                        return 1;
                    }
                } else {
                    std::cerr << "Error: Unsupported filter type '" << filterType3D << "'.\n";
                    return 1;
                }
            } else {
                std::cerr << "Error: " << arg << " requires a filter type.\n";
                return 1;
            }
        } else {
            std::cerr << "Error: Unknown option " << arg << "\n";
            return 1;
        }
    }

    // Load the volume
    Volume volume;
    if (!volume.loadFromDirectory(volumePath, firstIndex, lastIndex, ".png")) {
        std::cerr << "Failed to load volume." << std::endl;
        return 1;
    }

    std::cout << "Volume loaded successfully!" << std::endl;
    std::cout << "  Width: " << volume.getWidth() << std::endl;
    std::cout << "  Height: " << volume.getHeight() << std::endl;
    std::cout << "  Depth: " << volume.getDepth() << std::endl;
    std::cout << "  Channels: " << volume.getChannels() << std::endl;

    // Apply 3D filtering if requested.
    if (do3DFilter) {
        Filter3D filter3d;
        // Choose an output directory for the filtered slices.
        std::string filterOutputDir = "filtered_volume";
        if (filterType3D == "Gaussian" || filterType3D == "gaussian") {
            filter3d.applyGaussianBlur(volume, filterKernelSize, filterSigma, filterOutputDir);
        } else if (filterType3D == "Median" || filterType3D == "median") {
            filter3d.applyMedianBlur(volume, filterKernelSize, filterOutputDir);
        }
        // IMPORTANT:
        // The current implementations of applyGaussianBlur and applyMedianBlur write the filtered slices
        // to disk but do not update the 'volume' object.
        // If you wish to further process the filtered volume (e.g., perform slicing or projection on it),
        // consider modifying your Filter3D functions to update the volume's data or return a new Volume.
    }

    Image resultImage(nullptr, 0, 0, 0);

    // Perform slicing or projection on the (potentially filtered) volume.
    if (doSlice) {
        std::cout << "Applying slice: " << slicePlane << " at " << sliceConstant << std::endl;
        if (slicePlane == "XZ") {
            resultImage = volume.sliceXZ(sliceConstant);
        } else if (slicePlane == "YZ") {
            resultImage = volume.sliceYZ(sliceConstant);
        } else {
            std::cerr << "Error: Invalid slice plane. Must be XZ or YZ.\n";
            return 1;
        }
    } else if (!projectionType.empty()) {
        std::vector<unsigned char> volumeData = volume.getData();
        int width = volume.getWidth();
        int height = volume.getHeight();
        int depth = volume.getDepth();
        int channels = volume.getChannels();

        if (projectionType == "MIP") {
            resultImage = Projection::maximumIntensityProjection(volumeData, width, height, depth, channels);
        } else if (projectionType == "MinIP") {
            resultImage = Projection::minimumIntensityProjection(volumeData, width, height, depth, channels);
        } else if (projectionType == "meanAIP") {
            resultImage = Projection::averageIntensityProjection(volumeData, width, height, depth, channels);
        } else if (projectionType == "medianAIP") {
            resultImage = Projection::medianIntensityProjection(volumeData, width, height, depth, channels);
        } else {
            std::cerr << "Error: Invalid projection type.\n";
            return 1;
        }
    } else {
        std::cerr << "Error: Must provide either -s or -p option.\n";
        return 1;
    }

    if (!stbi_write_png(outputFile.c_str(), resultImage.getWidth(), resultImage.getHeight(),
                          resultImage.getChannels(), resultImage.getData(),
                          resultImage.getWidth() * resultImage.getChannels())) {
        std::cerr << "Error writing output image: " << outputFile << std::endl;
        return 1;
    }

    std::cout << "Operation saved to " << outputFile << std::endl;
    return 0;
}