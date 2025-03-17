#include "filter.h"
#include <iostream>
#include <cstring>
#include <cmath>

// Constructor: store a copy of the provided image.
Filter::Filter(const Image& image) : image_(image) {}

// Destructor.
Filter::~Filter() {}

// Stub implementations for each filter.
// Returns a copy of the original image to ensure proper function calls.
Image Filter::grayscale() {
    std::cout << "Applying grayscale filter..." << std::endl;

    int width = image_.getWidth();
    int height = image_.getHeight();
    int channels = image_.getChannels();

    // Check that the image has at least 3 channels (RGB)
    if (channels < 3) {
        std::cerr << "Error: Image does not have enough color channels for grayscale conversion!" << std::endl;
        return image_;
    }

    // Allocate a new buffer for the modified image data.
    int imageSize = width * height * channels;
    unsigned char* newData = new unsigned char[imageSize];

    unsigned char* oldData = image_.getData();
    for (int i = 0; i < width * height; i++) {
        int index = i * channels;
        unsigned char r = oldData[index];
        unsigned char g = oldData[index + 1];
        unsigned char b = oldData[index + 2];

        // Calculate luminance using the standard formula.
        unsigned char gray = static_cast<unsigned char>(std::round(0.2126 * r + 0.7152 * g + 0.0722 * b));

        // Set the grayscale value in the new buffer for R, G, and B channels.
        newData[index]     = gray;
        newData[index + 1] = gray;
        newData[index + 2] = gray;

        // Preserve the alpha channel if it exists.
        if (channels == 4) {
            newData[index + 3] = oldData[index + 3];
        }
    }

    // Create and return a new Image object based on the grayscale data.
    // (Assuming the Image constructor takes ownership or makes its own copy.)
    Image newImage(newData, width, height, channels);
    return newImage;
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
