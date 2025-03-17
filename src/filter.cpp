#include "filter.h"

// Constructor: store a copy of the provided image.
Filter::Filter(const Image& image) : image_(image) {}

// Destructor.
Filter::~Filter() {}

// Stub implementations for each filter.
// Returns a copy of the original image to ensure proper function calls.

Image Filter::grayscale() {
    return image_; // TODO: Implement grayscale conversion
}

Image Filter::applyBrightness(int brightness) {
    return image_; // TODO: Implement brightness adjustment
}

Image Filter::applyHistogramEqualization() {
    return image_; // TODO: Implement histogram equalization
}

Image Filter::applyThresholding(int threshold) {
    return image_; // TODO: Implement thresholding
}

Image Filter::applySaltPepperNoise(double noiseDensity) {
    return image_; // TODO: Implement salt & pepper noise
}

Image Filter::applyBoxBlur() {
    return image_; // TODO: Implement box blur
}

Image Filter::applyGaussianBlur(double sigma) {
    return image_; // TODO: Implement Gaussian blur
}

Image Filter::applyMedianBlur(int kernelSize) {
    return image_; // TODO: Implement median blur
}

Image Filter::applySharpening() {
    return image_; // TODO: Implement sharpening
}

Image Filter::applySobelFilter() {
    return image_; // TODO: Implement Sobel edge detection
}

Image Filter::applyPrewittFilter() {
    return image_; // TODO: Implement Prewitt edge detection
}

Image Filter::applyScharrFilter() {
    return image_; // TODO: Implement Scharr edge detection
}

Image Filter::applyRobertsCrossFilter() {
    return image_; // TODO: Implement Roberts' Cross edge detection
}
