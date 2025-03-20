/**
 * @file slice.h
 * @brief Declaration of slicing operations for 3D volumetric datasets.
 *
 * This file defines the Slice class, which provides static methods to extract 2D slices 
 * from a 3D volume along different planes:
 * - **XZ Slice**: Extracts a cross-sectional slice along the XZ plane at a specified Y-coordinate.
 * - **YZ Slice**: Extracts a cross-sectional slice along the YZ plane at a specified X-coordinate.
 *
 * These slicing techniques allow visualization of 3D volumetric data from different perspectives,
 * which is particularly useful in medical imaging, scientific research, and 3D data analysis.
 *
 * @author [Tianheng Xiong]
 * @date [YYYY-MM-DD]
 */

#ifndef SLICE_H
#define SLICE_H

#include "image.h" // Include Image.h

/**
 * @class Slice
 * @brief A class providing static methods for extracting 2D slices from a 3D volume.
 *
 * The Slice class allows extracting cross-sectional images from a volumetric dataset
 * along the XZ and YZ planes.
 */
class Slice {
public:
    static Image xzSlice(const std::vector<unsigned char>& data, int width, int height, int depth, int channels, int y);
    static Image yzSlice(const std::vector<unsigned char>& data, int width, int height, int depth, int channels, int x);
};

#endif // SLICE_H