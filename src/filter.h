#ifndef FILTER_H
#define FILTER_H

#include <iostream>
#include <vector>
#include <cmath>
#include "image.h"

using Kernel = std::vector<std::vector<int>>;

class EdgeDetectionFilter {
public:
    virtual ~EdgeDetectionFilter() = default;
    Image apply(const Image& img);

protected:
    virtual std::pair<Kernel, Kernel> getKernels() = 0;

private:
    Image grayscale(const Image& img);
    double convolvePixel(const unsigned char* data, int width, int height, int x, int y, const Kernel& kernel);
};

class SobelFilter : public EdgeDetectionFilter {
protected:
    std::pair<Kernel, Kernel> getKernels() override;
};

class PrewittFilter : public EdgeDetectionFilter {
protected:
    std::pair<Kernel, Kernel> getKernels() override;
};

class ScharrFilter : public EdgeDetectionFilter {
protected:
    std::pair<Kernel, Kernel> getKernels() override;
};

class RobertsCrossFilter : public EdgeDetectionFilter {
protected:
    std::pair<Kernel, Kernel> getKernels() override;
};

class Filter {
public:
    Filter(const Image& image);
    ~Filter();

    Image grayscale();
    Image applyBrightness(int brightness);
    Image applyHistogramEqualization();
    Image applyThresholding(int threshold);
    Image applySaltPepperNoise(double noiseDensity);
    Image applyBoxBlur();
    Image applyGaussianBlur(double sigma);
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