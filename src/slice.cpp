#include "Slice.h"
#include <iostream>

Image Slice::xzSlice(const std::vector<unsigned char>& data, int width, int height, int depth, int channels, int y) {
    if (y < 1 || y > height) {
        std::cerr << "Error: y coordinate out of range." << std::endl;
        return Image(nullptr, 0, 0, 0); // Return an empty image
    }

    unsigned char* sliceData = new unsigned char[width * depth * channels];
    if (!sliceData) {
        std::cerr << "Error: Memory allocation failed." << std::endl;
        return Image(nullptr, 0, 0, 0); // Return an empty image
    }

    for (int z = 0; z < depth; ++z) {
        for (int x = 0; x < width; ++x) {
            for (int c = 0; c < channels; ++c) {
                int sourceIndex = ((depth - 1 - z) * height * width + (y - 1) * width + x) * channels + c;
                int destIndex = (z * width + x) * channels + c;
                sliceData[destIndex] = data[sourceIndex];
            }
        }
    }
    return Image(sliceData, width, depth, channels);
}

Image Slice::yzSlice(const std::vector<unsigned char>& data, int width, int height, int depth, int channels, int x) {
    if (x < 1 || x > width) {
        std::cerr << "Error: x coordinate out of range." << std::endl;
        return Image(nullptr, 0, 0, 0); // Return an empty image
    }

    unsigned char* sliceData = new unsigned char[height * depth * channels];
    if (!sliceData) {
        std::cerr << "Error: Memory allocation failed." << std::endl;
        return Image(nullptr, 0, 0, 0); // Return an empty image
    }

    for (int z = 0; z < depth; ++z) {
        for (int y = 0; y < height; ++y) {
            for (int c = 0; c < channels; ++c) {
                int sourceIndex = ((depth - 1 - z) * height * width + y * width + (x - 1)) * channels + c;
                int destIndex = (z * height + y) * channels + c;
                sliceData[destIndex] = data[sourceIndex];
            }
        }
    }
    return Image(sliceData, height, depth, channels);
}