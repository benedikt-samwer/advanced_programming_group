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

    // Allocate a new buffer for a 1-channel grayscale image
    int imageSize = width * height; // 1 channel
    unsigned char* newData = new unsigned char[imageSize];

    unsigned char* oldData = image_.getData();
    for (int i = 0; i < width * height; i++) {
        int index = i * channels; // Index in the original multi-channel buffer
        unsigned char r = oldData[index];
        unsigned char g = oldData[index + 1];
        unsigned char b = oldData[index + 2];

        // Calculate luminance using the standard formula
        unsigned char gray = static_cast<unsigned char>(std::round(0.2126 * r + 0.7152 * g + 0.0722 * b));

        // Store the grayscale value in the single-channel buffer
        newData[i] = gray; // One value per pixel
    }

    // Create and return a new Image object with 1 channel
    Image newImage(newData, width, height, 1);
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
    std::cout << "Applying salt and pepper noise with density: " << noiseDensity << std::endl;

    int width = image_.getWidth();
    int height = image_.getHeight();
    int channels = image_.getChannels();
    unsigned char* oldData = image_.getData();
    int imageSize = width * height * channels; // calculate number of pixels

    // Create a copy of the original image data to modify.
    unsigned char* newData = new unsigned char[imageSize];
    std::memcpy(newData, oldData, imageSize);

    //Calculate the number of pixels to add noise to (should be integer)
    int noisePixels = static_cast<int>(width * height * noiseDensity);
    std::srand(std::time(0)); // Seed the random number generator

    for (int i = 0; i < noisePixels; ++i) {
        int pixelIndex = std::rand() % (width * height);
        int channelIndex = pixelIndex * channels;

        unsigned char noiseValue = std::rand() % 2 == 0 ? 0 : 255;

        for (int c = 0; c < channels; ++c) {
            newData[channelIndex + c] = noiseValue;
        }
    }

    // Create and return a new Image object with the noise applied.
    Image newImage(newData, width, height, channels);
    return newImage;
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

#include "filter.h"
#include <iostream>
#include <cmath>
#include <cstring>

Image Filter::applySobelFilter() {
    std::cout << "Applying Sobel filter..." << std::endl;

    Image grayImage = grayscale();
    int width = grayImage.getWidth();
    int height = grayImage.getHeight();
    int channels = grayImage.getChannels(); // Get the number of channels
    unsigned char* grayData = grayImage.getData();

    // Check the number of channels
    if (channels != 1) {
        std::cerr << "Warning: Grayscale image has " << channels 
                  << " channels; assuming R=G=B and using the first channel." << std::endl;
    }

    unsigned char* outputData = new unsigned char[width * height];

    // Adjust pixel access for multiple channels
    auto getPixel = [=](int x, int y) -> unsigned char {
        if (x < 0)       x = 0;
        if (x >= width)  x = width - 1;
        if (y < 0)       y = 0;
        if (y >= height) y = height - 1;
        int index = (y * width + x) * channels; // Base index for the pixel
        return grayData[index]; // Use the first channel (e.g., red)
    };

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int gx = -static_cast<int>(getPixel(x - 1, y - 1))
                     + static_cast<int>(getPixel(x + 1, y - 1))
                     - 2 * static_cast<int>(getPixel(x - 1, y))
                     + 2 * static_cast<int>(getPixel(x + 1, y))
                     - static_cast<int>(getPixel(x - 1, y + 1))
                     + static_cast<int>(getPixel(x + 1, y + 1));

            int gy = -static_cast<int>(getPixel(x - 1, y - 1))
                     - 2 * static_cast<int>(getPixel(x, y - 1))
                     - static_cast<int>(getPixel(x + 1, y - 1))
                     + static_cast<int>(getPixel(x - 1, y + 1))
                     + 2 * static_cast<int>(getPixel(x, y + 1))
                     + static_cast<int>(getPixel(x + 1, y + 1));

            int magnitude = static_cast<int>(std::sqrt(gx * gx + gy * gy));
            if (magnitude > 255)
                magnitude = 255;
            outputData[y * width + x] = static_cast<unsigned char>(magnitude);
        }
    }

    Image edgeImage(outputData, width, height, 1);
    return edgeImage;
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


// EdgeDetectionFilter Implementation
Image EdgeDetectionFilter::apply(const Image& img) {
    std::cout << "Applying edge detection filter..." << std::endl;

    // Step 1: Convert to grayscale if necessary
    Image gray = (img.getChannels() > 1) ? grayscale(img) : img;

    // Step 2: Get image dimensions and data
    int width = gray.getWidth();
    int height = gray.getHeight();
    const unsigned char* grayData = gray.getData();

    // Step 3: Get kernels from derived class
    auto [kernelX, kernelY] = getKernels();

    // Step 4: Compute gradient magnitudes and find maximum
    std::vector<double> magnitudes(width * height);
    double maxMag = 0.0;
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            double gx = convolvePixel(grayData, width, height, x, y, kernelX);
            double gy = convolvePixel(grayData, width, height, x, y, kernelY);
            double mag = std::sqrt(gx * gx + gy * gy);
            magnitudes[y * width + x] = mag;
            if (mag > maxMag) maxMag = mag;
        }
    }

    // Step 5: Normalize and create output image
    unsigned char* outputData = new unsigned char[width * height];
    double scale = (maxMag > 0) ? (255.0 / maxMag) : 1.0;
    for (size_t i = 0; i < magnitudes.size(); ++i) {
        outputData[i] = static_cast<unsigned char>(magnitudes[i] * scale);
    }

    Image edgeImage(outputData, width, height, 1);
    return edgeImage;
}

Image EdgeDetectionFilter::grayscale(const Image& img) {
    std::cout << "Applying grayscale filter..." << std::endl;

    int width = img.getWidth();
    int height = img.getHeight();
    int channels = img.getChannels();

    if (channels < 3) {
        std::cerr << "Error: Image does not have enough color channels for grayscale conversion!" << std::endl;
        return img;
    }

    unsigned char* newData = new unsigned char[width * height];
    const unsigned char* oldData = img.getData();

    for (int i = 0; i < width * height; ++i) {
        int index = i * channels;
        unsigned char r = oldData[index];
        unsigned char g = oldData[index + 1];
        unsigned char b = oldData[index + 2];
        // Luminance formula as specified
        unsigned char gray = static_cast<unsigned char>(std::round(0.2126 * r + 0.7152 * g + 0.0722 * b));
        newData[i] = gray;
    }

    return Image(newData, width, height, 1);
}

double EdgeDetectionFilter::convolvePixel(const unsigned char* data, int width, int height, int x, int y, const Kernel& kernel) {
    int kHeight = kernel.size();
    if (kHeight == 0) return 0.0;
    int kWidth = kernel[0].size();
    int kCenterX = kWidth / 2;
    int kCenterY = kHeight / 2;
    double sum = 0.0;

    for (int ky = 0; ky < kHeight; ++ky) {
        for (int kx = 0; kx < kWidth; ++kx) {
            int imgX = x + kx - kCenterX;
            int imgY = y + ky - kCenterY;
            // Clamp boundaries
            if (imgX < 0) imgX = 0;
            if (imgX >= width) imgX = width - 1;
            if (imgY < 0) imgY = 0;
            if (imgY >= height) imgY = height - 1;
            sum += kernel[ky][kx] * static_cast<double>(data[imgY * width + imgX]);
        }
    }
    return sum;
}