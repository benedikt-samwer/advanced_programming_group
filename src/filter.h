#ifndef FILTER_H
#define FILTER_H

#include <iostream>
#include <vector>
#include <cmath>
#include "image.h"

using Kernel = std::vector<std::vector<int>>;

class EdgeDetectionFilter {
public:
    enum class FilterType { Sobel, Prewitt, Scharr, RobertsCross };
    Image apply(const Image& img, FilterType type);

private:
    std::pair<Kernel, Kernel> getKernels(FilterType type);
    Image grayscale(const Image& img);
    double convolvePixel(const unsigned char* data, int width, int height, int x, int y, const Kernel& kernel);
};

class Filter {
public:
    Filter(const Image& image);
    ~Filter();

    Image grayscale();
    Image applyBrightness(int brightness);
    Image applyHistogramEqualization(const std::string& colorSpace = "HSV");
    Image applyThresholding(int threshold, const std::string& colorSpace = "HSV");
    Image applySaltPepperNoise(double noiseDensity);
    Image applyBoxBlur(int kernelSize);
    Image applyGaussianBlur(int kernelSize, double sigma = 2.0);
    Image applyMedianBlur(int kernelSize);
    Image applySharpening();

    Image applySobelFilter();
    Image applyPrewittFilter();
    Image applyScharrFilter();
    Image applyRobertsCrossFilter();

private:
    Image image_; // Store the original Image object.
};

#endif