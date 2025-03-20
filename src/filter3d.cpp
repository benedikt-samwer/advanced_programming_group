/**
 * @file filter3d.cpp
 * @brief Implementation of 3D filtering operations for volumetric data.
 *
 * This file contains the implementation of 3D filtering functions, including:
 * - Median Blur: Applies a median filter to smooth out noise.
 * - Gaussian Blur: Applies a Gaussian filter to smooth the volume while preserving edges.
 *
 * The filtered volume slices are saved as 2D images in the specified output directory.
 *
 * @author [Your Name]
 * @date [YYYY-MM-DD]
 */

#include "filter3d.h"
#include "stb_image_write.h"
#include <vector>
#include <algorithm>
#include <iostream>
#include <cmath>
#include <filesystem>

namespace fs = std::filesystem;

inline int getVoxelIndex(int x, int y, int z, int width, int height, int channels, int c) {
    return ((z * height + y) * width + x) * channels + c;
}

// Apply Median Blur
/**
 * @brief Applies a median blur filter to a 3D volume.
 *
 * This function performs a median blur on a 3D volume dataset using a given kernel size.
 * The median blur is applied independently to each voxel by replacing it with the median
 * of its surrounding neighborhood. The processed slices are saved as images in the specified output directory.
 *
 * @param volume The 3D volume dataset to be filtered.
 * @param kernelSize The size of the kernel (must be an odd number).
 * @param outputDirectory The directory where the processed 2D slices will be saved as PNG files.
 */
void Filter3D::applyMedianBlur(Volume& volume, int kernelSize, const std::string& outputDirectory) {
    int width = volume.getWidth();
    int height = volume.getHeight();
    int depth = volume.getDepth();
    int channels = volume.getChannels();

    if (kernelSize % 2 == 0) {
        std::cerr << "Error: Kernel size must be an odd number." << std::endl;
        return;
    }

    if (!fs::exists(outputDirectory)) {
        fs::create_directories(outputDirectory);
    }

    int halfKernel = kernelSize / 2;
    std::vector<unsigned char> newData(volume.getData().size());
    const std::vector<unsigned char>& volumeData = volume.getData();

    std::cout << "Applying Median Filter with kernel size: " << kernelSize << std::endl;

    for (int z = 0; z < depth; ++z) {
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                for (int c = 0; c < channels; ++c) {
                    std::vector<unsigned char> neighbors;
                    for (int dz = -halfKernel; dz <= halfKernel; ++dz) {
                        for (int dy = -halfKernel; dy <= halfKernel; ++dy) {
                            for (int dx = -halfKernel; dx <= halfKernel; ++dx) {
                                int nz = std::clamp(z + dz, 0, depth - 1);
                                int ny = std::clamp(y + dy, 0, height - 1);
                                int nx = std::clamp(x + dx, 0, width - 1);
                                int index = getVoxelIndex(nx, ny, nz, width, height, channels, c);
                                neighbors.push_back(volumeData[index]);
                            }
                        }
                    }
                    std::sort(neighbors.begin(), neighbors.end());
                    unsigned char medianValue = neighbors[neighbors.size() / 2];
                    int index = getVoxelIndex(x, y, z, width, height, channels, c);
                    newData[index] = medianValue;
                }
            }
        }
        // Save each slice as an image
        std::string outputFile = outputDirectory + "/median_filtered_" + std::to_string(z) + ".png";
        if (!stbi_write_png(outputFile.c_str(), width, height, channels,
                              &newData[z * width * height * channels], width * channels)) {
            std::cerr << "Error: Failed to save filtered image at depth " << z << std::endl;
        }
    }

    // Update the volume's data with the filtered result.
    volume.setData(newData);

    std::cout << "Median Filter applied successfully! Filtered images saved in: " << outputDirectory << std::endl;
}

// Apply Gaussian Blur
/**
 * @brief Applies a Gaussian blur filter to a 3D volume.
 *
 * This function performs a Gaussian blur on a 3D volume dataset using a given kernel size
 * and standard deviation (sigma). The Gaussian blur is applied by convolving the voxel
 * intensities with a 3D Gaussian kernel. The processed slices are saved as images in the specified output directory.
 *
 * @param volume The 3D volume dataset to be filtered.
 * @param kernelSize The size of the Gaussian kernel (must be an odd number).
 * @param sigma The standard deviation of the Gaussian distribution.
 * @param outputDirectory The directory where the processed 2D slices will be saved as PNG files.
 */
void Filter3D::applyGaussianBlur(Volume& volume, int kernelSize, double sigma, const std::string& outputDirectory) {
    int width = volume.getWidth();
    int height = volume.getHeight();
    int depth = volume.getDepth();
    int channels = volume.getChannels();

    if (kernelSize % 2 == 0) {
        std::cerr << "Error: Kernel size must be an odd number." << std::endl;
        return;
    }

    if (!fs::exists(outputDirectory)) {
        fs::create_directories(outputDirectory);
    }

    int halfKernel = kernelSize / 2;
    int kernelSize3D = (2 * halfKernel + 1) * (2 * halfKernel + 1) * (2 * halfKernel + 1);
    std::vector<double> kernel(kernelSize3D);
    double sum = 0.0;
    int kIndex = 0;

    // Build the 3D Gaussian kernel.
    for (int dz = -halfKernel; dz <= halfKernel; ++dz) {
        for (int dy = -halfKernel; dy <= halfKernel; ++dy) {
            for (int dx = -halfKernel; dx <= halfKernel; ++dx) {
                double value = std::exp(-(dx * dx + dy * dy + dz * dz) / (2 * sigma * sigma));
                kernel[kIndex++] = value;
                sum += value;
            }
        }
    }
    for (double& k : kernel) {
        k /= sum;
    }

    std::vector<unsigned char> newData(volume.getData().size());
    const std::vector<unsigned char>& volumeData = volume.getData();

    std::cout << "Applying Gaussian Filter with kernel size: " << kernelSize << " and sigma: " << sigma << std::endl;

    for (int z = 0; z < depth; ++z) {
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                for (int c = 0; c < channels; ++c) {
                    double sumWeighted = 0.0;
                    double sumWeights = 0.0;
                    kIndex = 0;
                    for (int dz = -halfKernel; dz <= halfKernel; ++dz) {
                        for (int dy = -halfKernel; dy <= halfKernel; ++dy) {
                            for (int dx = -halfKernel; dx <= halfKernel; ++dx) {
                                int nz = std::clamp(z + dz, 0, depth - 1);
                                int ny = std::clamp(y + dy, 0, height - 1);
                                int nx = std::clamp(x + dx, 0, width - 1);
                                int voxelIndex = getVoxelIndex(nx, ny, nz, width, height, channels, c);
                                sumWeighted += kernel[kIndex] * volumeData[voxelIndex];
                                sumWeights += kernel[kIndex];
                                kIndex++;
                            }
                        }
                    }
                    unsigned char newValue = static_cast<unsigned char>(sumWeighted / sumWeights);
                    int voxelIndex = getVoxelIndex(x, y, z, width, height, channels, c);
                    newData[voxelIndex] = newValue;
                }
            }
        }
        // Save each slice as an image
        std::string outputFile = outputDirectory + "/gaussian_filtered_" + std::to_string(z) + ".png";
        if (!stbi_write_png(outputFile.c_str(), width, height, channels,
                              &newData[z * width * height * channels], width * channels)) {
            std::cerr << "Error: Failed to save filtered image at depth " << z << std::endl;
        }
    }

    // Update the volume's data with the filtered result.
    volume.setData(newData);

    std::cout << "Gaussian Filter applied successfully! Filtered images saved in: " << outputDirectory << std::endl;
}