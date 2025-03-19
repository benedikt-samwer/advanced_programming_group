#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <filesystem>
#include <regex>

#include "image.h"
#include "filter.h"
#include "volume.h"
#include "projection.h"
#include "filter3d.h"

namespace fs = std::filesystem;

// Helper for 2D images: search common directories.
std::string getImagePath(const std::string& input) {
    if (fs::exists(input))
        return input;
    std::string parentImagesPath = "../Images/" + input;
    if (fs::exists(parentImagesPath))
        return parentImagesPath;
    std::string imagesPath = "Images/" + input;
    if (fs::exists(imagesPath))
        return imagesPath;
    return "";
}

int main(int argc, char* argv[]) {
    // Ensure we have at least mode and one extra argument.
    if (argc < 3) {
        std::cerr << "Usage:\n"
                  << "  ./APImageFilters -i <input.png> [options...] <output.png>\n"
                  << "  ./APImageFilters -d <volume_directory> [options...] <output.png>\n";
        return 1;
    }
    
    std::string mode = argv[1];
    
    if (mode == "-i") {
        std::string inputPath = getImagePath(argv[2]);
        if (inputPath.empty()) {
            std::cerr << "Error: File '" << argv[2] << "' not found.\n";
            return 1;
        }
        std::string outputFile = argv[argc - 1];

        // Flags for 2D processing
        bool doGreyscale = false, doBrightness = false, doHistogram = false, doThreshold = false;
        bool doSaltPepper = false, doBlur = false, doEdge = false, doSharpen = false;
        int brightnessValue = 0, thresholdValue = 128, blurKernelSize = 3;
        double saltPepperAmt = 0.0, blurSigma = 1.0;
        std::string thresholdColorSpace = "HSV", blurType = "", edgeType = "";
        std::string histColorSpace = "HSV";

        // Parse arguments from argv[3] to argv[argc-2]
        for (int i = 3; i < argc - 1; i++) {
            std::string arg = argv[i];
            if (arg == "-g" || arg == "--greyscale") {
                doGreyscale = true;
            }
            else if (arg == "-b" || arg == "--brightness") {
                doBrightness = true;
                // 检查下一个参数是否存在且不以 '-' 开头
                if (i + 1 < argc - 1 && argv[i + 1][0] != '-') {
                    try {
                        int temp = std::stoi(argv[i + 1]);
                        // 如果用户输入的值超出[-255, 255]范围，则设置为 -999 触发自动调整
                        if (temp < -255 || temp > 255) {
                            brightnessValue = -999;
                        } else {
                            brightnessValue = temp;
                        }
                    } catch (const std::exception& e) {
                        // 如果转换失败，则设置为 -999
                        brightnessValue = -999;
                    }
                    i++; // 跳过这个数值参数
                } else {
                    // 如果 -b 后面没有跟数值，则自动调整
                    brightnessValue = -999;
                }
            }
            
            else if (arg == "-h" || arg == "--histogram") {
                doHistogram = true;
                // Check if next argument is a valid color space
                if (i + 1 < argc - 1) {
                    std::string nextArg = argv[i + 1];
                    if (nextArg == "HSV" || nextArg == "HSL" ||
                        nextArg == "hsv" || nextArg == "hsl") {
                        histColorSpace = nextArg;
                        i++; // Skip the color space parameter
                    }
                }
            }
            else if (arg == "-t" || arg == "--threshold") {
                if (i + 1 < argc - 1) {
                    thresholdValue = std::stoi(argv[++i]);
                    doThreshold = true;
                    if (i + 1 < argc - 1 && argv[i + 1][0] != '-') {
                        thresholdColorSpace = argv[++i];
                    }
                } else {
                    std::cerr << "Error: " << arg << " requires a value\n";
                    return 1;
                }
            }
            else if (arg == "-n" || arg == "--saltpepper" || arg == "-s") {
                if (i + 1 < argc - 1) {
                    saltPepperAmt = std::stod(argv[++i]);
                    doSaltPepper = true;
                } else {
                    std::cerr << "Error: " << arg << " requires a noise amount\n";
                    return 1;
                }
            }
            else if (arg == "-r" || arg == "--blur") {
                if (i + 1 < argc - 1) {
                    blurType = argv[++i];
                    if ((blurType == "Gaussian" || blurType == "gaussian") && i + 2 < argc - 1) {
                        blurKernelSize = std::stoi(argv[++i]);
                        blurSigma = std::stod(argv[++i]);
                        doBlur = true;
                    } else if ((blurType == "Box" || blurType == "Median") && i + 1 < argc - 1) {
                        blurKernelSize = std::stoi(argv[++i]);
                        doBlur = true;
                    } else {
                        std::cerr << "Error: Invalid blur parameters\n";
                        return 1;
                    }
                } else {
                    std::cerr << "Error: " << arg << " requires a filter type\n";
                    return 1;
                }
            }
            else if (arg == "-e" || arg == "--edge") {
                if (i + 1 < argc - 1) {
                    edgeType = argv[++i];
                    doEdge = true;
                } else {
                    std::cerr << "Error: " << arg << " requires a filter type\n";
                    return 1;
                }
            }
            else if (arg == "-p" || arg == "--sharpen") {
                doSharpen = true;
            }
            else {
                std::cerr << "Error: Unknown option " << arg << "\n";
                return 1;
            }
        }

        // Load image using stb_image
        int widthImg, heightImg, channelsImg;
        unsigned char* data = stbi_load(inputPath.c_str(), &widthImg, &heightImg, &channelsImg, 0);
        if (!data) {
            std::cerr << "Error loading image: " << inputPath << "\n";
            return 1;
        }

        Image image(data, widthImg, heightImg, channelsImg);
        Filter filter(image);
        Image processedImage = image; // Initial image

        std::vector<std::function<Image(const Image&)>> filterStack;

        if (doBrightness) {
            filterStack.push_back([brightnessValue](const Image& img) {
                return Filter(img).applyBrightness(brightnessValue);
            });
        }
        if (doGreyscale) {
            filterStack.push_back([](const Image& img) {
                return Filter(img).grayscale();
            });
        }
        if (doHistogram) {
            // Pass the chosen histogram color space to the function
            filterStack.push_back([histColorSpace](const Image& img) {
                return Filter(img).applyHistogramEqualization(histColorSpace);
            });
        }
        if (doSaltPepper) {
            filterStack.push_back([saltPepperAmt](const Image& img) {
                return Filter(img).applySaltPepperNoise(saltPepperAmt);
            });
        }
        if (doBlur) {
            if (blurType == "Gaussian" || blurType == "gaussian") {
                filterStack.push_back([blurKernelSize, blurSigma](const Image& img) {
                    return Filter(img).applyGaussianBlur(blurKernelSize, blurSigma);
                });
            } else if (blurType == "Box") {
                filterStack.push_back([blurKernelSize](const Image& img) {
                    return Filter(img).applyBoxBlur(blurKernelSize);
                });
            } else if (blurType == "Median") {
                filterStack.push_back([blurKernelSize](const Image& img) {
                    return Filter(img).applyMedianBlur(blurKernelSize);
                });
            }
        }
        if (doEdge) {
            filterStack.push_back([edgeType](const Image& img) {
                std::string edgeTypeLower = edgeType;
                std::transform(edgeTypeLower.begin(), edgeTypeLower.end(), edgeTypeLower.begin(), ::tolower);
                if (edgeTypeLower == "sobel") {
                    return Filter(img).applySobelFilter();
                } else if (edgeTypeLower == "prewitt") {
                    return Filter(img).applyPrewittFilter();
                } else if (edgeTypeLower == "scharr") {
                    return Filter(img).applyScharrFilter();
                } else if (edgeTypeLower == "robertscross") {
                    return Filter(img).applyRobertsCrossFilter();
                } else {
                    std::cerr << "Error: Unsupported edge type '" << edgeType << "'\n";
                    return img;
                }
            });
        }
        if (doSharpen) {
            filterStack.push_back([](const Image& img) {
                return Filter(img).applySharpening();
            });
        }
        if (doThreshold) {
            filterStack.push_back([thresholdValue, thresholdColorSpace](const Image& img) {
                return Filter(img).applyThresholding(thresholdValue, thresholdColorSpace);
            });
        }

        std::cout << "Applying filters in the following order:\n";
        int filterIndex = 1;
        for (const auto& f : filterStack) {
            std::cout << "Filter " << filterIndex++ << " applied.\n";
            processedImage = f(processedImage);
        }
        std::cout << "All filters applied successfully.\n";

        int stride = processedImage.getWidth() * processedImage.getChannels();
        if (!stbi_write_png(outputFile.c_str(), processedImage.getWidth(), processedImage.getHeight(),
                              processedImage.getChannels(), processedImage.getData(), stride)) {
            std::cerr << "Error writing output image: " << outputFile << "\n";
            stbi_image_free(data);
            return 1;
        }
        std::cout << "Wrote output image: " << outputFile << "\n";
        stbi_image_free(data);
    }
    else if (mode == "-d") {
        // ***********************
        // 3D Volume Processing
        // ***********************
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
        std::string volumePath = argv[2];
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

        // Parse command-line arguments for volume processing (from argv[3] to argv[argc-1])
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
            std::string filterOutputDir = "filtered_volume";
            if (filterType3D == "Gaussian" || filterType3D == "gaussian") {
                filter3d.applyGaussianBlur(volume, filterKernelSize, filterSigma, filterOutputDir);
            } else if (filterType3D == "Median" || filterType3D == "median") {
                filter3d.applyMedianBlur(volume, filterKernelSize, filterOutputDir);
            }
            // Now the volume's data has been updated via setData.
        }

        Image resultImage(nullptr, 0, 0, 0);
        // Perform slicing or projection on the (potentially filtered) volume.
        if (doSlice) {
            std::cout << "Applying slice: " << slicePlane << " at " << sliceConstant << std::endl;
            if (slicePlane == "XZ")
                resultImage = volume.sliceXZ(sliceConstant);
            else if (slicePlane == "YZ")
                resultImage = volume.sliceYZ(sliceConstant);
            else {
                std::cerr << "Error: Invalid slice plane. Must be XZ or YZ.\n";
                return 1;
            }
        } else if (!projectionType.empty()) {
            std::vector<unsigned char> volumeData = volume.getData();
            int width = volume.getWidth();
            int height = volume.getHeight();
            int depth = volume.getDepth();
            int channels = volume.getChannels();

            if (projectionType == "MIP")
                resultImage = Projection::maximumIntensityProjection(volumeData, width, height, depth, channels);
            else if (projectionType == "MinIP")
                resultImage = Projection::minimumIntensityProjection(volumeData, width, height, depth, channels);
            else if (projectionType == "meanAIP")
                resultImage = Projection::averageIntensityProjection(volumeData, width, height, depth, channels);
            else if (projectionType == "medianAIP")
                resultImage = Projection::medianIntensityProjection(volumeData, width, height, depth, channels);
            else {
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
    }
    else {
        std::cerr << "Error: Unknown mode '" << mode << "'. Use -i for images or -d for volumes.\n";
        return 1;
    }
    
    return 0;
}  