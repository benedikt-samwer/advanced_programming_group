/**
 * @file volume.cpp
 * @brief Implementation of the Volume class for handling 3D volumetric data.
 *
 * This file implements the `Volume` class, which allows loading volumetric data
 * from image sequences, extracting 2D slices, and updating the volume data.
 *
 * The class supports:
 * - Loading image slices from a directory and assembling them into a 3D volume.
 * - Extracting **XZ** and **YZ** slices from the volume.
 * - Updating the volume data with a new dataset.
 *
 * @author [Your Name]
 * @date [YYYY-MM-DD]
 */

#include "volume.h"
#include "stb_image.h"
#include <iostream>
#include <filesystem>
#include <algorithm>
#include "slice.h"
#include <regex>

namespace fs = std::filesystem;

/**
 * @brief Loads a 3D volume from a sequence of 2D images in a directory.
 *
 * This function reads images from a specified directory, sorts them, and assembles
 * them into a 3D volume. It supports filtering images by prefix and selecting a range
 * using `firstIndex` and `lastIndex`.
 *
 * @param inputPath The directory containing image slices.
 * @param firstIndex The first image index to load.
 * @param lastIndex The last image index to load.
 * @param extension The file extension of the images (e.g., ".png").
 * @return `true` if the volume was successfully loaded, `false` otherwise.
 */
bool Volume::loadFromDirectory(const std::string& inputPath, int firstIndex, int lastIndex, const std::string& extension) {
    fs::path path(inputPath);
    std::string directory;
    std::string prefix;
    
    // If the inputPath is a directory, use it directly and use an empty prefix.
    if (fs::is_directory(path)) {
        directory = inputPath;
        prefix = "";
    } else {
        directory = path.parent_path().string();
        prefix = path.filename().string();
    }

    if (!fs::exists(directory) || !fs::is_directory(directory)) {
        std::cerr << "Error: Invalid directory path: " << directory << std::endl;
        return false;
    }

    std::vector<std::string> filenames;
    for (const auto& entry : fs::directory_iterator(directory)) {
        if (entry.path().extension() == extension) {
            filenames.push_back(entry.path().filename().string());
        }
    }

    if (filenames.empty()) {
        std::cerr << "Error: No image files found in directory: " << directory << std::endl;
        return false;
    }

    std::sort(filenames.begin(), filenames.end());
    int totalFiles = filenames.size();

    if (firstIndex < 0) firstIndex = 0;
    if (lastIndex < 0 || lastIndex >= totalFiles) lastIndex = totalFiles - 1;

    if (firstIndex > lastIndex) {
        std::cerr << "Error: Invalid index range." << std::endl;
        return false;
    }

    // Filter filenames by prefix if a prefix is provided.
    std::vector<std::pair<int, std::string>> indexedFiles;
    std::regex numRegex(R"(\d+)");
    for (const auto& filename : filenames) {
        std::smatch match;
        // If no prefix is provided, include all filenames.
        if (prefix.empty() || filename.rfind(prefix, 0) == 0) {
            // If a prefix is provided, strip it off; otherwise, use the full filename.
            std::string subStr = prefix.empty() ? filename : filename.substr(prefix.length());
            if (std::regex_search(subStr, match, numRegex)) {
                try {
                    int index = std::stoi(match.str());
                    indexedFiles.emplace_back(index, filename);
                } catch (const std::invalid_argument& e) {
                    std::cerr << "Error: Invalid filename format - " << filename << std::endl;
                    return false;
                }
            }
        }
    }

    std::sort(indexedFiles.begin(), indexedFiles.end());

    // Load images from firstIndex to lastIndex.
    for (int i = firstIndex; i <= lastIndex; ++i) {
        std::string fullPath = fs::path(directory) / indexedFiles[i].second;
        int w, h, c;
        unsigned char* slice = stbi_load(fullPath.c_str(), &w, &h, &c, 0);

        if (!slice) {
            std::cerr << "Failed to load image: " << fullPath << std::endl;
            return false;
        }

        if (i == firstIndex) {
            width = w;
            height = h;
            channels = c;
        } else if (w != width || h != height || c != channels) {
            std::cerr << "Error: Image dimensions or channels mismatch in: " << fullPath << std::endl;
            stbi_image_free(slice);
            return false;
        }

        data.insert(data.end(), slice, slice + (w * h * c));
        stbi_image_free(slice);
    }

    depth = lastIndex - firstIndex + 1;
    return true;
}

/**
 * @brief Extracts a 2D XZ slice from the 3D volume at a specified Y-coordinate.
 *
 * This function extracts a slice along the **XZ plane** (depth vs. width) at a given
 * Y-coordinate and returns it as a 2D `Image` object.
 *
 * @param y The Y-coordinate at which to extract the slice.
 * @return Image A 2D slice of the volume along the XZ plane.
 */
Image Volume::sliceXZ(int y) const {
    return Slice::xzSlice(data, width, height, depth, channels, y);
}

/**
 * @brief Extracts a 2D YZ slice from the 3D volume at a specified X-coordinate.
 *
 * This function extracts a slice along the **YZ plane** (depth vs. height) at a given
 * X-coordinate and returns it as a 2D `Image` object.
 *
 * @param x The X-coordinate at which to extract the slice.
 * @return Image A 2D slice of the volume along the YZ plane.
 */
Image Volume::sliceYZ(int x) const {
    return Slice::yzSlice(data, width, height, depth, channels, x);
}

/**
 * @brief Updates the volume's data with a new dataset.
 *
 * This function replaces the existing volume data with new data. It ensures that
 * the new dataset matches the expected size based on the volume's dimensions.
 *
 * @param newData The new volume data to be set.
 */
void Volume::setData(const std::vector<unsigned char>& newData) {
    size_t expectedSize = static_cast<size_t>(width * height * depth * channels);
    if (newData.size() != expectedSize) {
        std::cerr << "Error: New data size (" << newData.size()
                  << ") does not match expected volume dimensions (" << expectedSize << ")." << std::endl;
        return;
    }
    data = newData;
}