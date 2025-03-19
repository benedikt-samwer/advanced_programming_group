#include "volume.h"
#include "stb_image.h"
#include <iostream>
#include <filesystem>
#include <algorithm>
#include "slice.h"
#include <regex>

namespace fs = std::filesystem;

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

Image Volume::sliceXZ(int y) const {
    return Slice::xzSlice(data, width, height, depth, channels, y);
}

Image Volume::sliceYZ(int x) const {
    return Slice::yzSlice(data, width, height, depth, channels, x);
}

void Volume::setData(const std::vector<unsigned char>& newData) {
    size_t expectedSize = static_cast<size_t>(width * height * depth * channels);
    if (newData.size() != expectedSize) {
        std::cerr << "Error: New data size (" << newData.size()
                  << ") does not match expected volume dimensions (" << expectedSize << ")." << std::endl;
        return;
    }
    data = newData;
}