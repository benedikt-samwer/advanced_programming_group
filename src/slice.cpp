/**
 * @file slice.cpp
 * @brief Implementation of slicing operations for 3D volumetric datasets.
 *
 * This file provides methods to extract 2D slices from a 3D volume along different planes:
 * - **XZ Slice**: Extracts a cross-sectional slice along the XZ plane at a specified Y-coordinate.
 * - **YZ Slice**: Extracts a cross-sectional slice along the YZ plane at a specified X-coordinate.
 *
 * These slicing techniques allow visualization of 3D volumetric data from different perspectives,
 * which is particularly useful in medical imaging and scientific applications.
 *
 * @author [Tianheng Xiong]
 * @date [YYYY-MM-DD]
 */

#include "slice.h"
#include <iostream>

/**
 * @brief Extracts a 2D XZ slice from a 3D volumetric dataset at a specified Y-coordinate.
 *
 * This function extracts a slice along the XZ plane from a 3D volumetric dataset at the
 * given Y-coordinate. The extracted slice maintains the width and depth of the original
 * dataset and preserves the number of channels per pixel.
 *
 * @param data The 3D image data stored as a linearized vector of unsigned char values.
 * @param width The width of the 3D dataset.
 * @param height The height of the 3D dataset.
 * @param depth The depth of the 3D dataset.
 * @param channels The number of color channels per pixel.
 * @param y The Y-coordinate at which the slice is extracted (1-based index).
 * @return Image A new Image object containing the extracted XZ slice.
 */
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

/**
 * @brief Extracts a 2D YZ slice from a 3D volumetric dataset at a specified X-coordinate.
 *
 * This function extracts a slice along the YZ plane from a 3D volumetric dataset at the
 * given X-coordinate. The extracted slice maintains the height and depth of the original
 * dataset and preserves the number of channels per pixel.
 *
 * @param data The 3D image data stored as a linearized vector of unsigned char values.
 * @param width The width of the 3D dataset.
 * @param height The height of the 3D dataset.
 * @param depth The depth of the 3D dataset.
 * @param channels The number of color channels per pixel.
 * @param x The X-coordinate at which the slice is extracted (1-based index).
 * @return Image A new Image object containing the extracted YZ slice.
 */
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