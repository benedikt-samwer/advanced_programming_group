/**
 * @file projection.h
 * @brief Declaration of projection methods for 3D volumetric data.
 *
 * This file defines the Projection class, which provides static methods to 
 * generate 2D projections from 3D volumetric datasets. The available projections include:
 * - **Maximum Intensity Projection (MIP)**: Retains the highest intensity for each pixel.
 * - **Minimum Intensity Projection (MinIP)**: Retains the lowest intensity for each pixel.
 * - **Average Intensity Projection (AIP)**: Computes the mean intensity across depth slices.
 * - **Median Intensity Projection (MedIP)**: Computes the median intensity for each pixel.
 *
 * These methods are useful in volume rendering and medical imaging applications.
 *
 * @author [Your Name]
 * @date [YYYY-MM-DD]
 */

 #ifndef PROJECTION_H
 #define PROJECTION_H
 
 #include <vector>
 #include "image.h"
 
 /**
  * @class Projection
  * @brief A class providing static methods for 3D volume projections.
  *
  * The Projection class implements multiple methods to generate 2D projections
  * from 3D volumetric data using different intensity-based techniques.
  */
 class Projection {
 public:
     static Image maximumIntensityProjection(const std::vector<unsigned char>& data, int width, int height, int depth, int channels);
     static Image minimumIntensityProjection(const std::vector<unsigned char>& data, int width, int height, int depth, int channels);
     static Image averageIntensityProjection(const std::vector<unsigned char>& data, int width, int height, int depth, int channels);
     static Image medianIntensityProjection(const std::vector<unsigned char>& data, int width, int height, int depth, int channels);
 private:
     Projection() = default;
     static unsigned char calculateMedian(std::vector<unsigned char>& intensities);
     static void bubbleSort(std::vector<unsigned char>& intensities);
 };
 
 #endif // PROJECTION_H