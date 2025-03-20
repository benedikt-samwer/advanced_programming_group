/**
 * @file filter3d.h
 * @brief Header file for 3D filtering operations on volumetric data.
 *
 * This file declares the Filter3D class, which provides methods for applying
 * filtering operations to 3D volumetric data:
 * - **Median Blur**: Reduces noise by replacing each voxel with the median of its neighborhood.
 * - **Gaussian Blur**: Applies a Gaussian filter to smooth the volume while preserving important structures.
 *
 * These methods modify the volume data and save the filtered 2D slices as PNG images.
 *
 * @author [Your Name]
 * @date [YYYY-MM-DD]
 */
#ifndef FILTER3D_H
#define FILTER3D_H

#include "volume.h"
#include <string>

/**
 * @class Filter3D
 * @brief Provides 3D filtering operations for volumetric data.
 *
 * The `Filter3D` class contains static methods to apply filtering techniques to a
 * 3D volume dataset. These methods modify voxel intensities to enhance or preprocess
 * volume rendering.
 *
 * The following filtering techniques are supported:
 * - **Median Blur**: Replaces each voxel with the median value of its neighborhood.
 * - **Gaussian Blur**: Convolves the volume with a Gaussian kernel to smooth the data.
 */
class Filter3D {
public:
    static void applyMedianBlur(Volume& volume, int kernelSize, const std::string& outputDirectory);
    static void applyGaussianBlur(Volume& volume, int kernelSize, double sigma, const std::string& outputDirectory);
};

#endif // FILTER3D_H
