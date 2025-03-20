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
    size_t neighborCount = kernelSize * kernelSize * kernelSize;
    std::vector<unsigned char> newData(volume.getData().size());
    const std::vector<unsigned char>& volumeData = volume.getData();
 
    std::cout << "Applying Median Filter with kernel size: " << kernelSize << std::endl;
 
    // Preallocate a vector to hold the neighborhood values.
    std::vector<unsigned char> neighbors(neighborCount);
 
    for (int z = 0; z < depth; ++z) {
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                for (int c = 0; c < channels; ++c) {
                    int idx = 0;
                    // Collect the neighborhood values.
                    for (int dz = -halfKernel; dz <= halfKernel; ++dz) {
                        for (int dy = -halfKernel; dy <= halfKernel; ++dy) {
                            for (int dx = -halfKernel; dx <= halfKernel; ++dx) {
                                int nz = std::clamp(z + dz, 0, depth - 1);
                                int ny = std::clamp(y + dy, 0, height - 1);
                                int nx = std::clamp(x + dx, 0, width - 1);
                                int voxelIndex = getVoxelIndex(nx, ny, nz, width, height, channels, c);
                                neighbors[idx++] = volumeData[voxelIndex];
                            }
                        }
                    }
                    // Find the median without a full sort.
                    auto medianIt = neighbors.begin() + (neighborCount / 2);
                    std::nth_element(neighbors.begin(), medianIt, neighbors.end());
                    unsigned char medianValue = *medianIt;
                    int voxelIndex = getVoxelIndex(x, y, z, width, height, channels, c);
                    newData[voxelIndex] = medianValue;
                }
            }
        }
        // Save each slice as an image.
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
 
    // Build 1D Gaussian kernel.
    std::vector<double> kernel1D(kernelSize);
    double sumKernel = 0.0;
    for (int i = -halfKernel; i <= halfKernel; ++i) {
        double value = std::exp(-(i * i) / (2 * sigma * sigma));
        kernel1D[i + halfKernel] = value;
        sumKernel += value;
    }
    // Normalize the kernel.
    for (double& k : kernel1D) {
        k /= sumKernel;
    }
 
    const std::vector<unsigned char>& volumeData = volume.getData();
    size_t dataSize = volumeData.size();
 
    // Convert original data to double for higher precision in intermediate steps.
    std::vector<double> data(dataSize);
    for (size_t i = 0; i < dataSize; i++) {
        data[i] = static_cast<double>(volumeData[i]);
    }
 
    // Intermediate buffers for separable convolution.
    std::vector<double> tempX(dataSize, 0.0);  // After x-direction pass.
    std::vector<double> tempY(dataSize, 0.0);  // After y-direction pass.
    std::vector<double> finalData(dataSize, 0.0);// After z-direction pass.
 
    // X-direction convolution.
    for (int z = 0; z < depth; ++z) {
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                for (int c = 0; c < channels; ++c) {
                    double sumWeighted = 0.0;
                    for (int dx = -halfKernel; dx <= halfKernel; ++dx) {
                        int nx = std::clamp(x + dx, 0, width - 1);
                        int index = getVoxelIndex(nx, y, z, width, height, channels, c);
                        sumWeighted += kernel1D[dx + halfKernel] * data[index];
                    }
                    int index = getVoxelIndex(x, y, z, width, height, channels, c);
                    tempX[index] = sumWeighted;
                }
            }
        }
    }
 
    // Y-direction convolution.
    for (int z = 0; z < depth; ++z) {
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                for (int c = 0; c < channels; ++c) {
                    double sumWeighted = 0.0;
                    for (int dy = -halfKernel; dy <= halfKernel; ++dy) {
                        int ny = std::clamp(y + dy, 0, height - 1);
                        int index = getVoxelIndex(x, ny, z, width, height, channels, c);
                        sumWeighted += kernel1D[dy + halfKernel] * tempX[index];
                    }
                    int index = getVoxelIndex(x, y, z, width, height, channels, c);
                    tempY[index] = sumWeighted;
                }
            }
        }
    }
 
    // Z-direction convolution.
    for (int z = 0; z < depth; ++z) {
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                for (int c = 0; c < channels; ++c) {
                    double sumWeighted = 0.0;
                    for (int dz = -halfKernel; dz <= halfKernel; ++dz) {
                        int nz = std::clamp(z + dz, 0, depth - 1);
                        int index = getVoxelIndex(x, y, nz, width, height, channels, c);
                        sumWeighted += kernel1D[dz + halfKernel] * tempY[index];
                    }
                    int index = getVoxelIndex(x, y, z, width, height, channels, c);
                    finalData[index] = sumWeighted;
                }
            }
        }
    }
 
    // Convert final data back to unsigned char.
    std::vector<unsigned char> newData(dataSize);
    for (size_t i = 0; i < dataSize; i++) {
        newData[i] = static_cast<unsigned char>(std::clamp(finalData[i], 0.0, 255.0));
    }
 
    // Save each slice as an image.
    for (int z = 0; z < depth; ++z) {
        std::string outputFile = outputDirectory + "/gaussian_filtered_" + std::to_string(z) + ".png";
        if (!stbi_write_png(outputFile.c_str(), width, height, channels,
&newData[z * width * height * channels], width * channels)) {
            std::cerr << "Error: Failed to save filtered image at depth " << z << std::endl;
        }
    }
 
    // Update the volume's data with the filtered result.
    volume.setData(newData);
 
    std::cout << "Gaussian Filter applied successfully using separable convolution! "
<< "Filtered images saved in: " << outputDirectory << std::endl;
}