/**
 * @file projection.cpp
 * @brief Implementation of projection methods for 3D volumetric data.
 *
 * This file contains functions for various projection techniques that generate
 * 2D images from 3D volumetric datasets:
 * - **Maximum Intensity Projection (MIP)**: Retains the maximum intensity for each pixel.
 * - **Minimum Intensity Projection (MinIP)**: Retains the minimum intensity for each pixel.
 * - **Average Intensity Projection (AIP)**: Computes the mean intensity across depth slices.
 * - **Median Intensity Projection (MedIP)**: Computes the median intensity for each pixel.
 *
 * These methods are commonly used in medical imaging and volume rendering.
 *
 * @author [Your Name]
 * @date [YYYY-MM-DD]
 */


#include "projection.h"
#include <algorithm>
#include <vector>
#include <numeric>

/**
 * @brief Sorts a vector of intensities using Bubble Sort.
 *
 * This function performs an in-place Bubble Sort to arrange intensity values in ascending order.
 * It is used internally for calculating the median intensity projection.
 *
 * @param intensities A reference to the vector of intensity values to be sorted.
 */
void Projection::bubbleSort(std::vector<unsigned char>& intensities) {
    bool swapped;
    for (size_t i = 0; i < intensities.size() - 1; ++i) {
        swapped = false;
        for (size_t j = 0; j < intensities.size() - i - 1; ++j) {
            if (intensities[j] > intensities[j + 1]) {
                std::swap(intensities[j], intensities[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) {
            break;
        }
    }
}

/**
 * @brief Computes the median value from a vector of intensity values.
 *
 * The function first sorts the intensity values and then returns the median.
 *
 * @param intensities A reference to the vector of intensity values.
 * @return The median intensity value.
 */
unsigned char Projection::calculateMedian(std::vector<unsigned char>& intensities) {
    bubbleSort(intensities);
    int mid = intensities.size() / 2;
    if (intensities.size() % 2 == 0) {
        return (intensities[mid - 1] + intensities[mid]) / 2;
    } else {
        return intensities[mid];
    }
}

/**
 * @brief Generates a Maximum Intensity Projection (MIP) from a 3D volume.
 *
 * The MIP retains the highest intensity value along the Z-axis for each (X, Y) pixel.
 * It is useful for highlighting the most prominent structures in volumetric data.
 *
 * @param data The 3D image data stored as a linear vector.
 * @param width The width of the volume.
 * @param height The height of the volume.
 * @param depth The depth of the volume.
 * @param channels The number of channels per pixel.
 * @return Image A 2D image representing the MIP projection.
 */
Image Projection::maximumIntensityProjection(const std::vector<unsigned char>& data, int width, int height, int depth, int channels) {
    // Pre-allocating result buffer and initialize with zeros
    std::vector<unsigned char> mipData(width * height * channels, 0);
    
    // Calculating total pixels in 2D slice
    const int pixelsPerSlice = width * height;
    
    // Processing each pixel position across all z-depths at once
    for (int pixelIndex = 0; pixelIndex < pixelsPerSlice; ++pixelIndex) {
        // For each pixel, find max intensity across all z-slices
        for (int c = 0; c < channels; ++c) {
            unsigned char maxVal = 0;
            
            // Step through z-slices for this pixel and channel
            for (int z = 0; z < depth; ++z) {
                int index = (z * pixelsPerSlice + pixelIndex) * channels + c;
                maxVal = std::max(maxVal, data[index]);
            }
            
            // Store result
            mipData[pixelIndex * channels + c] = maxVal;
        }
    }
    
    return Image(mipData.data(), width, height, channels);
}

/**
 * @brief Generates a Minimum Intensity Projection (MinIP) from a 3D volume.
 *
 * The MinIP retains the lowest intensity value along the Z-axis for each (X, Y) pixel.
 * It is useful for emphasizing low-intensity structures in volumetric data.
 *
 * @param data The 3D image data stored as a linear vector.
 * @param width The width of the volume.
 * @param height The height of the volume.
 * @param depth The depth of the volume.
 * @param channels The number of channels per pixel.
 * @return Image A 2D image representing the MinIP projection.
 */
Image Projection::minimumIntensityProjection(const std::vector<unsigned char>& data, int width, int height, int depth, int channels) {
    // Pre-allocate result buffer and initialize with max values
    std::vector<unsigned char> minipData(width * height * channels, 255);
    
    // Calculate total pixels in 2D slice
    const int pixelsPerSlice = width * height;
    
    // Process each pixel position across all z-depths at once
    for (int pixelIndex = 0; pixelIndex < pixelsPerSlice; ++pixelIndex) {
        // For each pixel, find min intensity across all z-slices
        for (int c = 0; c < channels; ++c) {
            unsigned char minVal = 255;
            
            // Step through z-slices for this pixel and channel
            for (int z = 0; z < depth; ++z) {
                int index = (z * pixelsPerSlice + pixelIndex) * channels + c;
                minVal = std::min(minVal, data[index]);
            }
            
            // Store result
            minipData[pixelIndex * channels + c] = minVal;
        }
    }
    
    // Create the Image object directly from minipData
    // No need for the intermediate raw pointer allocation
    return Image(minipData.data(), width, height, channels);
}

/**
 * @brief Generates an Average Intensity Projection (AIP) from a 3D volume.
 *
 * The AIP computes the mean intensity value along the Z-axis for each (X, Y) pixel.
 * It provides a smooth representation of the volumetric data.
 *
 * @param data The 3D image data stored as a linear vector.
 * @param width The width of the volume.
 * @param height The height of the volume.
 * @param depth The depth of the volume.
 * @param channels The number of channels per pixel.
 * @return Image A 2D image representing the AIP projection.
 */
Image Projection::averageIntensityProjection(const std::vector<unsigned char>& data, int width, int height, int depth, int channels) {
    std::vector<unsigned char> aipData(width * height * channels, 0);

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            for (int c = 0; c < channels; ++c) {
                int sumIntensity = 0;
                for (int z = 0; z < depth; ++z) {
                    int index = (z * width * height + y * width + x) * channels + c;
                    sumIntensity += data[index];
                }
                aipData[(y * width + x) * channels + c] = sumIntensity / depth;
            }
        }
    }

    // Convert aipData to a raw pointer
    unsigned char* aipDataRaw = new unsigned char[aipData.size()];
    std::copy(aipData.begin(), aipData.end(), aipDataRaw);

    // Create the Image object
    Image aipImage(aipDataRaw, width, height, channels);

    // Clean up the raw pointer
    delete[] aipDataRaw;

    return aipImage;
}

/**
 * @brief Generates an Average Median Intensity Projection (AMIP) from a 3D volume.
 *
 * The AMIP computes the median intensity value along the Z-axis for each (X, Y) pixel.
 * It provides a robust representation of the volumetric data, less sensitive to outliers.
 *
 * @param data The 3D image data stored as a linear vector.
 * @param width The width of the volume.
 * @param height The height of the volume.
 * @param depth The depth of the volume.
 * @param channels The number of channels per pixel.
 * @return Image A 2D image representing the AMIP projection.
 */
Image Projection::averageMedianIntensityProjection(const std::vector<unsigned char>& data, int width, int height, int depth, int channels) {
    std::vector<unsigned char> amipData(width * height * channels, 0);

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            for (int c = 0; c < channels; ++c) {
                std::vector<unsigned char> intensities(depth);
                for (int z = 0; z < depth; ++z) {
                    int index = (z * width * height + y * width + x) * channels + c;
                    intensities[z] = data[index];
                }
                unsigned char medianIntensity = calculateMedian(intensities);
                amipData[(y * width + x) * channels + c] = medianIntensity;
            }
        }
    }

    unsigned char* amipDataRaw = new unsigned char[amipData.size()];
    std::copy(amipData.begin(), amipData.end(), amipDataRaw);
    Image amipImage(amipDataRaw, width, height, channels);
    delete[] amipDataRaw;

    return amipImage;
}