#ifndef PROJECTION_H
#define PROJECTION_H

#include <vector>
#include "image.h"

class Projection {
public:
    static Image maximumIntensityProjection(const std::vector<unsigned char>& data, int width, int height, int depth, int channels);
    static Image minimumIntensityProjection(const std::vector<unsigned char>& data, int width, int height, int depth, int channels);
    static Image averageIntensityProjection(const std::vector<unsigned char>& data, int width, int height, int depth, int channels);
    static Image averageMedianIntensityProjection(const std::vector<unsigned char>& data, int width, int height, int depth, int channels);
private:
    Projection() = default;
    static unsigned char calculateMedian(std::vector<unsigned char>& intensities);
    static void bubbleSort(std::vector<unsigned char>& intensities);
};

#endif // PROJECTION_H
