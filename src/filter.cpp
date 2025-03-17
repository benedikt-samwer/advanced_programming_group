#include "filter.h"

Filter::Filter(const Image& image) : image_(image) {}

Filter::~Filter() {}

Image Filter::grayscale() {
    return Image();
}

Image Filter::applyBrightness(int brightness) {
    return Image();
}

Image Filter::applyHistogramEqualization() {
    return Image();
}

Image Filter::applyThresholding(int threshold) {
    return Image();
}

Image Filter::applySaltPepperNoise(double noiseDensity) {
    return Image();
}

Image Filter::applyBoxBlur() {
    return Image();
}

Image Filter::applyGaussianBlur(double sigma) {
    return Image();
}

Image Filter::applyMedianBlur(int kernelSize) {
    return Image();
}

Image Filter::applySharpening() {
    return Image();
}

Image Filter::applySobelFilter() {
    return Image();
}

Image Filter::applyPrewittFilter() {
    return Image();
}

Image Filter::applyScharrFilter() {
    return Image();
}

Image Filter::applyRobertsCrossFilter() {
    return Image();
}