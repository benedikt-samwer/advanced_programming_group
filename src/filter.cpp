/**
 * @file filter.cpp
 * @brief Implementation of image filtering operations.
 *
 * This file contains the implementation of various image filtering techniques
 * used for image enhancement and preprocessing. The `Filter` class provides 
 * several filters, including:
 * 
 * - **Grayscale Conversion**: Converts an RGB image to grayscale.
 * - **Brightness Adjustment**: Adjusts image brightness with optional auto-normalization.
 * - **Histogram Equalization**: Enhances contrast by redistributing pixel intensities.
 * - **Thresholding**: Converts an image to binary format using a threshold.
 * - **Salt and Pepper Noise**: Adds random noise to simulate real-world distortions.
 * - **Box Blur**: Applies a simple averaging blur filter.
 * - **Gaussian Blur**: Uses a Gaussian kernel to smooth the image.
 * - **Median Blur**: Replaces each pixel with the median of its neighborhood.
 * - **Sharpening**: Enhances image details using a Laplacian kernel.
 * - **Edge Detection Filters**:
 *     - Sobel
 *     - Prewitt
 *     - Scharr
 *     - Roberts Cross
 * 
 * The filtering operations are designed to work on grayscale and color images
 * and support various kernel sizes and configurations.
 *
 * @author **Benedikt Pilgrim** - Implemented grayscale conversion and edge detection filters.
 * @author **Boming Lu** - Developed brightness adjustment and thresholding functions.
 * @author **Jiayi Wang** - Implemented histogram equalization.
 * @author **Tianheng Xiong** - Added salt & pepper noise and box blur.
 * @author **Aditi Srivastava** - Created Gaussian and median blur functions.
 * @author **Duarte Alexandrino** - Implemented sharpening filter.
 *
 */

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

/**
 * @brief Converts an image to grayscale.
 * 
 * Uses the standard luminance formula to convert RGB images to grayscale.
 * 
 * @return Image The grayscale image.
 * 
 * @author [Benedikt Pilgrim]
 * @date [YYYY-MM-DD]
 */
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
    // Do not delete newData; let Image manage it
    return Image(newData, width, height, 1);
}

/**
 * @brief Adjusts the brightness of an image.
 * 
 * This function modifies the brightness of an image by adding a constant value 
 * to each pixel. If set to `-999`, the function automatically normalizes brightness
 * to an average of 128.
 * 
 * @param brightness The brightness adjustment value in the range [-255, 255].
 *        If set to -999, the function will auto-adjust brightness.
 * 
 * @return Image The brightness-adjusted image.
 * 
 * @author [Boming Lu]
 * @date [YYYY-MM-DD]
 */
Image Filter::applyBrightness(int brightness) {
    int width = image_.getWidth();
    int height = image_.getHeight();
    int channels = image_.getChannels();
    int size = width * height * channels;

    // Check for invalid image dimensions
    if (width <= 0 || height <= 0 || channels <= 0) {
        std::cerr << "Error: Invalid image dimensions or channels in applyBrightness.\n";
        return image_; // Return the original image as a fallback
    }

    // Create a new data buffer to avoid modifying the original directly
    const unsigned char* oldData = image_.getData();
    unsigned char* newData = new unsigned char[size];
    std::memcpy(newData, oldData, size);

    if (brightness == -999) {
        // automatically adjust: calculate the average now
        long long sum = 0;
        for (int i = 0; i < size; ++i) {
            sum += newData[i];
        }
        int avgBrightness = static_cast<int>(sum / size);
        int adjustValue = 128 - avgBrightness;

        for (int i = 0; i < size; ++i) {
            int newValue = newData[i] + adjustValue;
            newData[i] = static_cast<unsigned char>(std::clamp(newValue, 0, 255));
        }
    }
    // if not automatically adjustment, check if it's in the range
    else if (brightness < -255 || brightness > 255) {
        std::cerr << "Error: Brightness value " << brightness << " is out of range [-255, 255]. Returning original image.\n";
        Image result(newData, width, height, channels);
        delete[] newData;
        return image_;
    }
    else {
        // directly apply on the pixel
        for (int i = 0; i < size; ++i) {
            int newValue = newData[i] + brightness;
            newData[i] = static_cast<unsigned char>(std::clamp(newValue, 0, 255));
        }
    }

    // return a new value
    Image result(newData, width, height, channels);
    delete[] newData;
    return result;
}

/**
 * @brief Applies histogram equalization to enhance contrast.
 *
 * Histogram equalization redistributes pixel intensities across the full range [0-255].
 * This is useful for improving image details in dark and bright regions.
 *
 * - For **grayscale images**, equalization is applied directly.
 * - For **RGB images**, equalization is applied to the intensity (V) channel in HSV space.
 *
 * @param colorSpace The color space to use for equalization ("HSV" or "HSL").
 * @return Image The histogram-equalized image.
 * 
 * @author [Jiayi Wang]
 * @date [YYYY-MM-DD]
 */
Image Filter::applyHistogramEqualization(const std::string& colorSpace) {
    int width = image_.getWidth();
    int height = image_.getHeight();
    int channels = image_.getChannels();
    int totalPixels = width * height;

    // Validate image dimensions
    if (width <= 0 || height <= 0 || channels <= 0) {
        std::cerr << "Error: Invalid image dimensions or channels.\n";
        return image_;
    }

    // Create a copy of the image data
    const unsigned char* oldData = image_.getData();
    unsigned char* newData = new unsigned char[width * height * channels];
    std::memcpy(newData, oldData, width * height * channels);

    if (channels == 1) {
        // Grayscale image: Equalize the single channel
        std::vector<int> hist(256, 0);
        for (int i = 0; i < totalPixels; ++i) {
            hist[newData[i]]++;
        }

        std::vector<int> cdf(256, 0);
        cdf[0] = hist[0];
        for (int i = 1; i < 256; ++i) {
            cdf[i] = cdf[i - 1] + hist[i];
        }

        int cdfMin = 0;
        for (int i = 0; i < 256; ++i) {
            if (cdf[i] > 0) {
                cdfMin = cdf[i];
                break;
            }
        }

        int denominator = totalPixels - cdfMin;
        if (denominator <= 0) {
            std::cerr << "Warning: All pixels have the same value; equalization skipped.\n";
            Image result(newData, width, height, channels);
            delete[] newData;
            return image_;
        }

        for (int i = 0; i < totalPixels; ++i) {
            unsigned char oldVal = newData[i];
            int mapped = static_cast<int>(
                std::round(((cdf[oldVal] - cdfMin) / static_cast<double>(denominator)) * 255.0)
            );
            newData[i] = static_cast<unsigned char>(std::clamp(mapped, 0, 255));
        }
    } else if (channels >= 3) {
        // Color image: Equalize intensity channel in HSV or HSL
        std::vector<float> intensityValues(totalPixels);
        for (int i = 0; i < totalPixels; ++i) {
            int idx = i * channels;
            unsigned char r = newData[idx];
            unsigned char g = newData[idx + 1];
            unsigned char b = newData[idx + 2];
            
            // Declare h, s, and intensity (V or L) before using them
            float h, s, intensity;
            
            if (colorSpace == "HSV") {
                image_.RGBtoHSV(r, g, b, h, s, intensity);
            } else { // HSL
                image_.RGBtoHSL(r, g, b, h, s, intensity);
            }
            intensityValues[i] = intensity; // Store intensity channel
        }

        // Build histogram for intensity (scaled to [0, 255])
        std::vector<int> hist(256, 0);
        for (int i = 0; i < totalPixels; ++i) {
            int intVal = static_cast<int>(intensityValues[i] * 255.0f);
            hist[intVal]++;
        }

        // Compute CDF
        std::vector<int> cdf(256, 0);
        cdf[0] = hist[0];
        for (int i = 1; i < 256; ++i) {
            cdf[i] = cdf[i - 1] + hist[i];
        }

        int cdfMin = 0;
        for (int i = 0; i < 256; ++i) {
            if (cdf[i] > 0) {
                cdfMin = cdf[i];
                break;
            }
        }

        int denominator = totalPixels - cdfMin;
        if (denominator <= 0) {
            std::cerr << "Warning: All intensity values are the same; equalization skipped.\n";
            Image result(newData, width, height, channels);
            delete[] newData;
            return image_;
        }

        // Apply equalization to intensity channel
        for (int i = 0; i < totalPixels; ++i) {
            int idx = i * channels;
            unsigned char r = newData[idx];
            unsigned char g = newData[idx + 1];
            unsigned char b = newData[idx + 2];

            float h, s, intensity;
            if (colorSpace == "HSV") {
                image_.RGBtoHSV(r, g, b, h, s, intensity);
            } else { // HSL
                image_.RGBtoHSL(r, g, b, h, s, intensity);
            }

            // Equalize intensity
            int intVal = static_cast<int>(intensity * 255.0f);
            int mappedIntensity = static_cast<int>(
                std::round(((cdf[intVal] - cdfMin) / static_cast<double>(denominator)) * 255.0)
            );
            mappedIntensity = std::clamp(mappedIntensity, 0, 255);
            float newIntensity = mappedIntensity / 255.0f;

            // Convert back to RGB
            if (colorSpace == "HSV") {
                image_.HSVtoRGB(h, s, newIntensity, r, g, b);
            } else { // HSL
                image_.HSLtoRGB(h, s, newIntensity, r, g, b);
            }

            // Update pixel data
            newData[idx] = r;
            newData[idx + 1] = g;
            newData[idx + 2] = b;
        }
    }

    // Return the new image
    Image result(newData, width, height, channels);
    delete[] newData;
    return result;
}

/**
 * @brief Applies binary thresholding to the image.
 * 
 * Converts an image to black and white based on a threshold value. If the image 
 * is grayscale, thresholding is applied directly. If the image is RGB, it is first 
 * converted to HSV or HSL, and thresholding is applied to the intensity channel.
 * 
 * @param threshold The threshold value (0-255).
 * @param colorSpace The color space used ("HSV" or "HSL").
 * @return Image The binary thresholded image.
 * 
 * @author [Boming Lu]
 * @date [YYYY-MM-DD]
 */
Image Filter::applyThresholding(int threshold, const std::string& colorSpace) {
    std::cerr << "Applying thresholding with threshold: " << threshold 
              << " using " << colorSpace << " color space...\n";

    int width = image_.getWidth();
    int height = image_.getHeight();
    int channels = image_.getChannels();
    unsigned char* imageData = image_.getData();

    // If the image is grayscale (single channel), apply threshold directly
    if (channels == 1) {
        unsigned char* newData = new unsigned char[width * height];

        for (int i = 0; i < width * height; i++) {
            newData[i] = (imageData[i] >= threshold) ? 255 : 0; // Binary threshold
        }

        Image finalImage(newData, width, height, 1);
        delete[] newData;
        return finalImage;
    }

    // If RGB, convert to grayscale first
    unsigned char* newData = new unsigned char[width * height * channels];

    for (int i = 0; i < width * height; i++) {
        int index = i * channels;
        unsigned char r = imageData[index];
        unsigned char g = imageData[index + 1];
        unsigned char b = imageData[index + 2];

        // Convert RGB to grayscale (Luminance approximation)
        unsigned char gray = static_cast<unsigned char>(0.299 * r + 0.587 * g + 0.114 * b);

        // Apply threshold
        unsigned char newVal = (gray >= threshold) ? 255 : 0;

        // Assign thresholded value to all color channels
        newData[index] = newVal;
        newData[index + 1] = newVal;
        newData[index + 2] = newVal;

        if (channels == 4) {
            newData[index + 3] = imageData[index + 3]; // Preserve alpha
        }
    }

    Image finalImage(newData, width, height, channels);
    delete[] newData;
    return finalImage;
}

/**
 * @brief Applies salt and pepper noise to the image.
 * 
 * Randomly converts a percentage of pixels to black (0) or white (255).
 * This simulates noise commonly seen in low-quality images.
 * 
 * @param noiseDensity Percentage of pixels (0-100) to be converted to noise.
 * @return Image The noisy image.
 * 
 * @author [Tianheng Xiong]
 * @date [YYYY-MM-DD]
 */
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
    int noisePixels = static_cast<int>(width * height * noiseDensity/100.0);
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

/**
 * @brief Applies a box blur to the image.
 * 
 * Each pixel is replaced with the average of its neighboring pixels within a given kernel size.
 * 
 * @param kernelSize The size of the kernel.
 * @return Image The box-blurred image.
 * 
 * @author [Tianheng Xiong]
 * @date [YYYY-MM-DD]
 */
Image Filter::applyBoxBlur(int kernelSize) {
    std::cout << "Applying box blur with kernel size: " << kernelSize << std::endl;

    int width = image_.getWidth();
    int height = image_.getHeight();
    int channels = image_.getChannels();
    unsigned char* oldData = image_.getData();
    int imageSize = width * height * channels;

    // Create a new buffer for the blurred image data.
    unsigned char* newData = new unsigned char[imageSize];
    std::memset(newData, 0, imageSize);

    // Calculate the kernel radius.
    int radius = kernelSize / 2;


    // Iterate through each pixel.
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            for (int c = 0; c < channels; ++c) {
                // Calculate the sum of neighboring pixels.
                int sum = 0;
                int count = 0;

                // Iterate through the kernel.
                for (int ky = -radius; ky <= radius; ++ky) {
                    for (int kx = -radius; kx <= radius; ++kx) {
                        int nx = x + kx;
                        int ny = y + ky;

                        // Check if the neighbor is within the image bounds.
                        if (nx >= 0 && nx < width && ny >= 0 && ny < height) {
                            sum += oldData[(ny * width + nx) * channels + c];
                            count++;
                        }
                    }
                }
                // Calculate the average and set the new pixel value.
                newData[(y * width + x) * channels + c] = static_cast<unsigned char>(sum / count);
            }
            }
        }
        Image newImage(newData, width, height, channels);
        return newImage;
    }
    
/**
 * @brief Applies a Gaussian blur to the image.
 * 
 * Uses a Gaussian kernel to smooth the image while preserving edges.
 * 
 * @param kernelSize The size of the Gaussian kernel.
 * @param sigma The standard deviation of the Gaussian distribution.
 * @return Image The blurred image.
 * 
 * @author [Aditi Srivastava]
 * @date [YYYY-MM-DD]
 */
Image Filter::applyGaussianBlur(int kernelSize, double sigma) {
        //
        if (kernelSize % 2 == 0) {
            kernelSize += 1;
        }
        int half = kernelSize / 2;
    
        int width = image_.getWidth();
        int height = image_.getHeight();
        int channels = image_.getChannels();
        unsigned char* srcData = image_.getData();
    
        // 
        std::vector<double> kernel(kernelSize * kernelSize);
        double sum = 0.0;
        double sigma2 = sigma * sigma;
        for (int y = -half; y <= half; ++y) {
            for (int x = -half; x <= half; ++x) {
                double value = std::exp(- (x * x + y * y) / (2 * sigma2));
                int index = (y + half) * kernelSize + (x + half);
                kernel[index] = value;
                sum += value;
            }
        }
        // 
        for (double &v : kernel) {
            v /= sum;
        }
    
        //
        int imageSize = width * height * channels;
        unsigned char* newData = new unsigned char[imageSize];
        // 
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                for (int c = 0; c < channels; ++c) {
                    double pixelSum = 0.0;
                    //
                    for (int ky = -half; ky <= half; ++ky) {
                        for (int kx = -half; kx <= half; ++kx) {
                            int sampleX = x + kx;
                            int sampleY = y + ky;
                            // 
                            if (sampleX < 0) sampleX = 0;
                            if (sampleY < 0) sampleY = 0;
                            if (sampleX >= width)  sampleX = width - 1;
                            if (sampleY >= height) sampleY = height - 1;
                            int imgIndex = (sampleY * width + sampleX) * channels + c;
                            int kernelIndex = (ky + half) * kernelSize + (kx + half);
                            pixelSum += srcData[imgIndex] * kernel[kernelIndex];
                        }
                    }
                    int outIndex = (y * width + x) * channels + c;
                    newData[outIndex] = static_cast<unsigned char>(std::round(pixelSum));
                }
            }
        }
    
        // 
        Image newImage(newData, width, height, channels);
        //
        delete[] newData;
        newData = nullptr;
        return newImage;
    }

/**
 * @brief Applies median blur to the image.
 * 
 * Each pixel is replaced by the median value of its neighboring pixels, reducing noise
 * while preserving edges.
 * 
 * @param kernelSize The size of the kernel.
 * @return Image The blurred image.
 * 
 * @author [Aditi Srivastava]
 * @date [YYYY-MM-DD]
 */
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

/**
 * @brief Applies a sharpening filter to the image using a Laplacian kernel.
 * 
 * Enhances image details by highlighting edges and fine structures.
 * 
 * @return Image The sharpened image.
 * 
 * @author [Duarte Alexandrino]
 * @date [YYYY-MM-DD]
 */
Image Filter::applySharpening() {
    std::cout << "Applying sharpening filter..." << std::endl;

    int width = image_.getWidth();
    int height = image_.getHeight();
    int channels = image_.getChannels();
    unsigned char* oldData = image_.getData();
    int imageSize = width * height * channels;

    // Create a new buffer for the sharpened image.
    unsigned char* newData = new unsigned char[imageSize];
    std::memcpy(newData, oldData, imageSize); // Copy original image data

    // Define the 3x3 Laplacian kernel for sharpening
    int kernel[3][3] = {
        {  0, -1,  0 },
        { -1,  4, -1 },
        {  0, -1,  0 }
    };

    // Apply convolution to each pixel (ignoring edges)
    for (int y = 1; y < height - 1; ++y) {
        for (int x = 1; x < width - 1; ++x) {
            for (int c = 0; c < channels; ++c) {
                int conv_sum = 0;
                for (int ky = -1; ky <= 1; ky++) {
                    for (int kx = -1; kx <= 1; kx++) {
                        int xx = x + kx;
                        int yy = y + ky;
                        int index = (yy * width + xx) * channels + c;
                        conv_sum += kernel[ky + 1][kx + 1] * oldData[index];
                    }
                }

                // Compute sharpened pixel
                int index = (y * width + x) * channels + c;
                int sharpened_val = oldData[index] + conv_sum;
                newData[index] = static_cast<unsigned char>(std::clamp(sharpened_val, 0, 255));
            }
        }
    }

    // Return the sharpened image
    Image sharpenedImage(newData, width, height, channels);
    delete[] newData; // Clean up since Image constructor copies the data
    newData = nullptr;
    return sharpenedImage;
}

/**
 * @brief Applies an edge detection filter to an image.
 * 
 * Uses convolution with a selected kernel (Sobel, Prewitt, Scharr, or Roberts Cross)
 * to detect edges in the image. If the image is not already grayscale, it is converted
 * to grayscale before applying the filter.
 * 
 * @param img The input image.
 * @param type The edge detection filter type (Sobel, Prewitt, Scharr, Roberts Cross).
 * @return Image The edge-detected image.
 * 
 * @author [Benedikt Pilgrim]
 * @date [YYYY-MM-DD]
 */
Image EdgeDetectionFilter::apply(const Image& img, FilterType type) {
    // Convert to grayscale if needed
    Image grayImg = (img.getChannels() > 1) ? grayscale(img) : img;
    int width = grayImg.getWidth();
    int height = grayImg.getHeight();

    // Allocate new buffer for output
    unsigned char* outData = new unsigned char[width * height];

    // Get the Sobel or Prewitt kernels
    auto [Gx, Gy] = getKernels(type);
    int kernelSize = Gx.size();
    int kHalf = kernelSize / 2;

    // Access grayscale image data
    const unsigned char* grayData = grayImg.getData();

    // Helper function to handle padding
    auto getPixelWithPadding = [&](int x, int y) -> unsigned char {
        if (x < 0) x = 0;
        if (x >= width) x = width - 1;
        if (y < 0) y = 0;
        if (y >= height) y = height - 1;
        return grayData[y * width + x];
    };

    // Apply convolution with padding
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            double gradX = 0.0, gradY = 0.0;

            for (int ky = 0; ky < kernelSize; ++ky) {
                for (int kx = 0; kx < kernelSize; ++kx) {
                    int imgX = x + (kx - kHalf);
                    int imgY = y + (ky - kHalf);

                    unsigned char pixelValue = getPixelWithPadding(imgX, imgY);
                    gradX += pixelValue * Gx[ky][kx];
                    gradY += pixelValue * Gy[ky][kx];
                }
            }

            // Compute gradient magnitude
            double magnitude = std::sqrt(gradX * gradX + gradY * gradY);
            int value = static_cast<int>(std::min(std::max(magnitude, 0.0), 255.0));
            outData[y * width + x] = static_cast<unsigned char>(value);
        }
    }

    // Return final image
    Image output(outData, width, height, 1);
    delete[] outData;
    return output;
}

/**
 * @brief Performs convolution on a single pixel.
 * 
 * This function applies a convolution operation using the specified kernel 
 * at a given pixel position in the image.
 * 
 * @param data Pointer to the image data.
 * @param width The image width.
 * @param height The image height.
 * @param x The x-coordinate of the pixel.
 * @param y The y-coordinate of the pixel.
 * @param kernel The convolution kernel.
 * @return double The computed convolution result.
 * 
 * @author [Benedikt Pilgrim]
 * @date [YYYY-MM-DD]
 */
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

/**
 * @brief Converts an image to grayscale.
 * 
 * If the image has multiple channels (RGB or RGBA), this function converts it 
 * to a single-channel grayscale image using the standard luminance formula.
 * 
 * @param img The input image.
 * @return Image The grayscale image.
 * 
 * @author [Benedikt Pilgrim]
 * @date [YYYY-MM-DD]
 */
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
    grayData = nullptr;

    return grayImg;
}

/**
 * @brief Retrieves convolution kernels for edge detection.
 * 
 * Returns the appropriate kernel pair (horizontal and vertical) based on the selected
 * edge detection filter type (Sobel, Prewitt, Scharr, or Roberts Cross).
 * 
 * @param type The selected filter type.
 * @return std::pair<Kernel, Kernel> The horizontal and vertical convolution kernels.
 * 
 * @author [Benedikt Pilgrim]
 * @date [YYYY-MM-DD]
 */
std::pair<Kernel, Kernel> EdgeDetectionFilter::getKernels(FilterType type) {
    switch (type) {
        case FilterType::Sobel:
            return { {{-1, 0, 1}, {-2, 0, 2}, {-1, 0, 1}}, {{-1, -2, -1}, {0, 0, 0}, {1, 2, 1}} };
        case FilterType::Prewitt:
            return { {{-1, 0, 1}, {-1, 0, 1}, {-1, 0, 1}}, {{-1, -1, -1}, {0, 0, 0}, {1, 1, 1}} };
        case FilterType::Scharr:
            return { {{-3, 0, 3}, {-10, 0, 10}, {-3, 0, 3}}, {{-3, -10, -3}, {0, 0, 0}, {3, 10, 3}} };
        case FilterType::RobertsCross:
            return { {{1, 0}, {0, -1}}, {{0, 1}, {-1, 0}} };
        default:
            throw std::invalid_argument("Unknown filter type");
    }
}

/**
 * @brief Applies the Sobel filter for edge detection.
 * 
 * Uses the Sobel operator to detect edges in an image.
 * 
 * @return Image The edge-detected image.
 * 
 * @author [Benedikt Pilgrim]
 * @date [YYYY-MM-DD]
 */
Image Filter::applySobelFilter() {
    EdgeDetectionFilter filter;
    return filter.apply(image_, EdgeDetectionFilter::FilterType::Sobel);
}

/**
 * @brief Applies the Prewitt filter for edge detection.
 * 
 * Uses the Prewitt operator to detect edges in an image.
 * 
 * @return Image The edge-detected image.
 * 
 * @author [Benedijkt Pilgrim]
 * @date [YYYY-MM-DD]
 */
Image Filter::applyPrewittFilter() {
    EdgeDetectionFilter filter;
    return filter.apply(image_, EdgeDetectionFilter::FilterType::Prewitt);
}

/**
 * @brief Applies the Scharr filter for edge detection.
 * 
 * Uses the Scharr operator to detect edges in an image.
 * 
 * @return Image The edge-detected image.
 * 
 * @author [Benedikt Pilgrim]
 * @date [YYYY-MM-DD]
 */
Image Filter::applyScharrFilter() {
    EdgeDetectionFilter filter;
    return filter.apply(image_, EdgeDetectionFilter::FilterType::Scharr);
}

/**
 * @brief Applies the Roberts Cross filter for edge detection.
 * 
 * Uses the Roberts Cross operator to detect edges in an image.
 * 
 * @return Image The edge-detected image.
 * 
 * @author [Benedikt Pilgrim]
 * @date [YYYY-MM-DD]
 */
Image Filter::applyRobertsCrossFilter() {
    EdgeDetectionFilter filter;
    return filter.apply(image_, EdgeDetectionFilter::FilterType::RobertsCross);
}



