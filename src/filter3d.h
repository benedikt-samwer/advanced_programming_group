#ifndef FILTER3D_H
#define FILTER3D_H

#include "volume.h"
#include <string>

class Filter3D {
public:
    static void applyMedianBlur(Volume& volume, int kernelSize, const std::string& outputDirectory);
    static void applyGaussianBlur(Volume& volume, int kernelSize, double sigma, const std::string& outputDirectory);
};

#endif // FILTER3D_H
