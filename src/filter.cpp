#include "filter.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <cstring>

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
    std::cout << "Applying thresholding with threshold: " << threshold << "..." << std::endl;

    int width = image_.getWidth();
    int height = image_.getHeight();
    int channels = image_.getChannels();

    if (channels < 3) {
        std::cerr << "Error: Image does not have enough color channels for thresholding!" << std::endl;
        return image_;
    }

    // Allocate new buffer for the thresholded image
    unsigned char* newData = new unsigned char[width * height * channels];

    // Detect if the image is already grayscale (i.e., all three channels are the same)
    bool isGrayscale = true;
    unsigned char* imageData = image_.getData();
    for (int i = 0; i < width * height; i++) {
        int index = i * channels;
        if (!(imageData[index] == imageData[index + 1] && imageData[index] == imageData[index + 2])) {
            isGrayscale = false;
            break;
        }
    }

    if (isGrayscale) {
        // Apply thresholding directly on grayscale intensity
        for (int i = 0; i < width * height; i++) {
            int index = i * channels;
            unsigned char intensity = imageData[index];  // Grayscale intensity

            unsigned char newVal = (intensity >= threshold) ? 255 : 0;

            // Assign to all channels to keep RGB format
            newData[index] = newVal;
            newData[index + 1] = newVal;
            newData[index + 2] = newVal;

            if (channels == 4) {
                newData[index + 3] = imageData[index + 3]; // Preserve alpha
            }
        }
    } else {
        // Convert image to HSV
        Image hsvImage = image_.toHSV();
        unsigned char* hsvData = hsvImage.getData();

        for (int i = 0; i < width * height; i++) {
            int index = i * channels;
            unsigned char v = hsvData[index + 2];  // Brightness channel

            unsigned char newV = (v >= threshold) ? 255 : 0;

            newData[index] = hsvData[index];   // Keep H
            newData[index + 1] = 0;            // Set S to 0 for a pure black & white effect
            newData[index + 2] = newV;         // Apply threshold to V

            if (channels == 4) {
                newData[index + 3] = hsvData[index + 3]; // Preserve alpha
            }
        }

        // Convert back to RGB
        Image thresholdedHSV(newData, width, height, channels);
        Image finalImage = thresholdedHSV.fromHSV();

        delete[] newData; // Free memory
        return finalImage;
    }

    Image finalImage(newData, width, height, channels);
    delete[] newData; // Free memory
    return finalImage;    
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
    std::cout << "Applying median blur with kernel size: " << kernelSize << std::endl;

    int width = image_.getWidth();
    int height = image_.getHeight();
    int channels = image_.getChannels();
    unsigned char* oldData = image_.getData();
    
    // Create a new array to store the blurred image data
    unsigned char* newData = new unsigned char[width * height * channels];

    int offset = kernelSize / 2; // Half of the kernel size

    // Helper function to get the pixel value at the (x, y) position
    auto getPixel = [&](int x, int y, int channel) -> unsigned char {
        // Clamp the pixel position to avoid out-of-bounds errors
        if (x < 0) x = 0;
        if (x >= width) x = width - 1;
        if (y < 0) y = 0;
        if (y >= height) y = height - 1;

        int index = (y * width + x) * channels + channel;
        return oldData[index];
    };

    // Apply the median blur for each pixel in the image
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            for (int c = 0; c < channels; c++) {
                // Collect the values in the kernel window
                std::vector<unsigned char> kernelValues;
                for (int ky = -offset; ky <= offset; ky++) {
                    for (int kx = -offset; kx <= offset; kx++) {
                        unsigned char pixelValue = getPixel(x + kx, y + ky, c);
                        kernelValues.push_back(pixelValue);
                    }
                }

                // Sort the kernel values to find the median
                std::sort(kernelValues.begin(), kernelValues.end());
                unsigned char median = kernelValues[kernelValues.size() / 2]; // Middle value is the median

                // Set the pixel to the median value
                int index = (y * width + x) * channels + c;
                newData[index] = median;
            }
        }
    }

    // Create and return a new image with the blurred data
    Image newImage(newData, width, height, channels);
    return newImage;
}

Image Filter::applySharpening() {
    return image_; // TODO: Implement sharpening
}
/*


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
*/
Image EdgeDetectionFilter::apply(const Image& img) {
    // Convert to grayscale if the image has more than 1 channel
    Image grayImg = (img.getChannels() > 1) ? grayscale(img) : img;
    int width = grayImg.getWidth();
    int height = grayImg.getHeight();

    // Allocate a temporary data array for the output image (single-channel)
    unsigned char* outData = new unsigned char[width * height];

    // Get the kernels for this filter (e.g., Sobel, Prewitt, etc.)
    auto [Gx, Gy] = getKernels();
    int kernelSize = Gx.size(); // Assume square kernels
    int kHalf = kernelSize / 2;

    // Access the grayscale image data
    const unsigned char* grayData = grayImg.getData();

    // Apply convolution with both kernels to compute gradient magnitude
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            double gradX = convolvePixel(grayData, width, height, x, y, Gx);
            double gradY = convolvePixel(grayData, width, height, x, y, Gy);
            double magnitude = std::sqrt(gradX * gradX + gradY * gradY);

            // Clamp the magnitude to [0, 255]
            int value = static_cast<int>(std::min(std::max(magnitude, 0.0), 255.0));
            outData[y * width + x] = static_cast<unsigned char>(value);
        }
    }

    // Create the output image with the computed data
    Image output(outData, width, height, 1);

    // Clean up the temporary array since Image makes its own copy
    delete[] outData;

    return output;
}
double EdgeDetectionFilter::convolvePixel(const unsigned char* data, int width, int height, int x, int y, const Kernel& kernel) {
    int kSize = kernel.size();
    int kHalf = kSize / 2;
    double sum = 0.0;

    for (int ky = 0; ky < kSize; ++ky) {
        for (int kx = 0; kx < kSize; ++kx) {
            int imgX = x + (kx - kHalf);
            int imgY = y + (ky - kHalf);

            // Boundary check
            if (imgX >= 0 && imgX < width && imgY >= 0 && imgY < height) {
                sum += data[imgY * width + imgX] * kernel[ky][kx];
            }
        }
    }

    return sum;
}
Image EdgeDetectionFilter::grayscale(const Image& img) {
    int width = img.getWidth();
    int height = img.getHeight();
    int channels = img.getChannels();

    // If the image has 1 channel or fewer, return it as is (already grayscale or invalid)
    if (channels <= 1) {
        return img;
    }

    // Allocate a new buffer for the single-channel grayscale image
    unsigned char* grayData = new unsigned char[width * height];
    const unsigned char* inData = img.getData();

    // Convert to grayscale using the luminance formula
    for (int i = 0; i < width * height; ++i) {
        int r = inData[i * channels];     // Red
        int g = inData[i * channels + 1]; // Green
        int b = inData[i * channels + 2]; // Blue
        // Standard luminance formula: Y = 0.299R + 0.587G + 0.114B
        grayData[i] = static_cast<unsigned char>(0.299 * r + 0.587 * g + 0.114 * b);
    }

    // Create a new single-channel Image object
    Image grayImg(grayData, width, height, 1);

    // Clean up the temporary buffer
    delete[] grayData;

    return grayImg;
}

std::pair<Kernel, Kernel> SobelFilter::getKernels() {
    Kernel Gx = {{-1, 0, 1}, {-2, 0, 2}, {-1, 0, 1}};
    Kernel Gy = {{-1, -2, -1}, {0, 0, 0}, {1, 2, 1}};
    return {Gx, Gy};
}

std::pair<Kernel, Kernel> PrewittFilter::getKernels() {
    Kernel Gx = {{-1, 0, 1}, {-1, 0, 1}, {-1, 0, 1}};
    Kernel Gy = {{-1, -1, -1}, {0, 0, 0}, {1, 1, 1}};
    return {Gx, Gy};
}

std::pair<Kernel, Kernel> ScharrFilter::getKernels() {
    Kernel Gx = {{-3, 0, 3}, {-10, 0, 10}, {-3, 0, 3}};
    Kernel Gy = {{-3, -10, -3}, {0, 0, 0}, {3, 10, 3}};
    return {Gx, Gy};
}

std::pair<Kernel, Kernel> RobertsCrossFilter::getKernels() {
    Kernel G1 = {{1, 0}, {0, -1}};
    Kernel G2 = {{0, 1}, {-1, 0}};
    return {G1, G2};
}

Image Filter::applySobelFilter() {
    SobelFilter sobel;
    return sobel.apply(image_);
}

Image Filter::applyPrewittFilter() {
    PrewittFilter prewitt;
    return prewitt.apply(image_);
}

Image Filter::applyScharrFilter() {
    ScharrFilter scharr;
    return scharr.apply(image_);
}

Image Filter::applyRobertsCrossFilter() {
    RobertsCrossFilter roberts;
    return roberts.apply(image_);
}