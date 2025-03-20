/**
 * @file image.cpp
 * @brief Implementation of the Image class for handling image data and color conversions.
 *
 * This file contains the implementation of the Image class, which provides:
 * - Image data management (copy, assignment, destruction).
 * - Getters for image properties (width, height, channels).
 * - RGB-to-HSV and HSV-to-RGB color conversions.
 * - RGB-to-HSL and HSL-to-RGB color conversions.
 * - Conversion functions to and from HSV and HSL color spaces.
 *
 * The class is designed to handle images efficiently while supporting various
 * transformations required in image processing.
 *
 * @author [Your Name]
 * @date [YYYY-MM-DD]
 */

#include "image.h"
#include <algorithm>
#include <cmath>
#include <cstring>

/**
 * @brief Constructs an Image object by copying the provided image data.
 *
 * Allocates memory and stores a copy of the image data, including width, height, 
 * and the number of channels.
 *
 * @param data Pointer to the raw image data.
 * @param width The width of the image.
 * @param height The height of the image.
 * @param channels The number of color channels in the image.
 */
Image::Image(unsigned char* data, int width, int height, int channels)
    : width_(width), height_(height), channels_(channels) {
    int size = width * height * channels;
    data_ = new unsigned char[size];
    std::memcpy(data_, data, size);
}

/**
 * @brief Copy constructor for Image.
 *
 * Creates a deep copy of the given Image object, including its pixel data.
 *
 * @param other The Image object to copy from.
 */
Image::Image(const Image& other)
    : width_(other.width_), height_(other.height_), channels_(other.channels_) {
    int size = width_ * height_ * channels_;
    data_ = new unsigned char[size];
    std::memcpy(data_, other.data_, size);
}

/**
 * @brief Assignment operator for Image.
 *
 * Copies the contents of one Image object to another, ensuring proper memory management.
 *
 * @param other The Image object to copy from.
 * @return Image& Reference to the modified Image object.
 */
Image& Image::operator=(const Image& other){
    if (this != &other) {
        delete[] data_;
        width_ = other.width_;
        height_ = other.height_;
        channels_ = other.channels_;
        int size = width_ * height_ * channels_;
        data_ = new unsigned char[size];
        std::memcpy(data_, other.data_, size);
    }
    return *this;
}

/**
 * @brief Destructor for the Image class.
 *
 * Frees the allocated memory used for storing image data.
 */
Image::~Image() {
    delete[] data_;
}

// Getters
/**
 * @brief Retrieves the raw image data.
 * @return Pointer to the image data.
 */
unsigned char* Image::getData() const { return data_; }

/**
 * @brief Retrieves the image width.
 * @return The width of the image.
 */
int Image::getWidth() const { return width_; }

/**
 * @brief Retrieves the image height.
 * @return The height of the image.
 */
int Image::getHeight() const { return height_; }

/**
 * @brief Retrieves the number of color channels in the image.
 * @return The number of channels per pixel.
 */
int Image::getChannels() const { return channels_; }

/**
 * @brief Converts an RGB color to HSV.
 *
 * Converts the given red, green, and blue (RGB) values to the hue, saturation, and 
 * value (HSV) color model.
 *
 * @param r Red component in range [0, 255].
 * @param g Green component in range [0, 255].
 * @param b Blue component in range [0, 255].
 * @param h Reference to store the computed hue in range [0, 360).
 * @param s Reference to store the computed saturation in range [0, 1].
 * @param v Reference to store the computed value in range [0, 1].
 */
void Image::RGBtoHSV(unsigned char r, unsigned char g, unsigned char b, float &h, float &s, float &v) {
    // Normalize to [0,1]
    float r_norm = r / 255.f;
    float g_norm = g / 255.f;
    float b_norm = b / 255.f;

    // Compute max, min and the difference
    float max_val = std::max({ r_norm, g_norm, b_norm });
    float min_val = std::min({ r_norm, g_norm, b_norm });
    float delta = max_val - min_val;

    // Value is the maximum channel value
    v = max_val;

    // Saturation calculation (avoid division by zero)
    s = (max_val == 0) ? 0 : delta / max_val;

    // Hue calculation
    if (delta == 0) {
        h = 0; // Undefined hue for grayscale; conventionally set to 0.
    } else {
        if (max_val == r_norm)
            h = 60.f * fmod(((g_norm - b_norm) / delta), 6.f);
        else if (max_val == g_norm)
            h = 60.f * (((b_norm - r_norm) / delta) + 2.f);
        else // max_val == b_norm
            h = 60.f * (((r_norm - g_norm) / delta) + 4.f);

        if (h < 0)
            h += 360.f;
    }
}

/**
 * @brief Converts an HSV color to RGB.
 *
 * Converts the given hue, saturation, and value (HSV) color model back to 
 * red, green, and blue (RGB) values.
 *
 * @param h Hue in range [0, 360).
 * @param s Saturation in range [0, 1].
 * @param v Value (brightness) in range [0, 1].
 * @param r Reference to store the computed red component in range [0, 255].
 * @param g Reference to store the computed green component in range [0, 255].
 * @param b Reference to store the computed blue component in range [0, 255].
 */
void Image::HSVtoRGB(float h, float s, float v, unsigned char &r, unsigned char &g, unsigned char &b) {
    float c = v * s;              // Chroma
    float h_prime = h / 60.f;
    float x = c * (1 - fabs(fmod(h_prime, 2) - 1));
    float r1, g1, b1;

    if (h_prime >= 0 && h_prime < 1) {
        r1 = c; g1 = x; b1 = 0;
    } else if (h_prime >= 1 && h_prime < 2) {
        r1 = x; g1 = c; b1 = 0;
    } else if (h_prime >= 2 && h_prime < 3) {
        r1 = 0; g1 = c; b1 = x;
    } else if (h_prime >= 3 && h_prime < 4) {
        r1 = 0; g1 = x; b1 = c;
    } else if (h_prime >= 4 && h_prime < 5) {
        r1 = x; g1 = 0; b1 = c;
    } else if (h_prime >= 5 && h_prime < 6) {
        r1 = c; g1 = 0; b1 = x;
    } else {
        r1 = 0; g1 = 0; b1 = 0;
    }

    float m = v - c;
    r = static_cast<unsigned char>(std::round((r1 + m) * 255));
    g = static_cast<unsigned char>(std::round((g1 + m) * 255));
    b = static_cast<unsigned char>(std::round((b1 + m) * 255));
}

/**
 * @brief Converts the entire image to the HSV color space.
 *
 * Each pixel's RGB values are transformed into HSV format. 
 * The hue is scaled to [0, 255] for storage.
 *
 * @return A new Image object in HSV color space.
 */
Image Image::toHSV() const {
    if (channels_ < 3) {
        std::cerr << "Error: Image does not have enough color channels for HSV conversion!" << std::endl;
        return *this;
    }

    int imageSize = width_ * height_ * channels_;
    unsigned char* hsvData = new unsigned char[imageSize];

    for (int i = 0; i < width_ * height_; i++) {
        int index = i * channels_;

        unsigned char r = data_[index];
        unsigned char g = data_[index + 1];
        unsigned char b = data_[index + 2];

        float h, s, v;
        RGBtoHSV(r, g, b, h, s, v);

        hsvData[index] = static_cast<unsigned char>(h / 360.0f * 255);  // Scale H to [0,255]
        hsvData[index + 1] = static_cast<unsigned char>(s * 255);       // Scale S to [0,255]
        hsvData[index + 2] = static_cast<unsigned char>(v * 255);       // Scale V to [0,255]

        if (channels_ == 4) {
            hsvData[index + 3] = data_[index + 3];  // Preserve alpha
        }
    }

    return Image(hsvData, width_, height_, channels_);
}

/**
 * @brief Converts the entire image from HSV to RGB.
 *
 * Each pixel's HSV values are transformed back into the RGB format.
 *
 * @return A new Image object in RGB color space.
 */
Image Image::fromHSV() const {
    if (channels_ < 3) {
        std::cerr << "Error: Image does not have enough color channels for RGB conversion!" << std::endl;
        return *this;
    }

    int imageSize = width_ * height_ * channels_;
    unsigned char* rgbData = new unsigned char[imageSize];

    for (int i = 0; i < width_ * height_; i++) {
        int index = i * channels_;

        float h = (data_[index] / 255.0f) * 360.0f;  // Convert H back to [0,360)
        float s = data_[index + 1] / 255.0f;         // Convert S back to [0,1]
        float v = data_[index + 2] / 255.0f;         // Convert V back to [0,1]

        unsigned char r, g, b;
        HSVtoRGB(h, s, v, r, g, b);

        rgbData[index] = r;
        rgbData[index + 1] = g;
        rgbData[index + 2] = b;

        if (channels_ == 4) {
            rgbData[index + 3] = data_[index + 3];  // Preserve alpha
        }
    }

    return Image(rgbData, width_, height_, channels_);
}

/**
 * @brief Converts an RGB color to HSL.
 *
 * Converts the given red, green, and blue (RGB) values to the 
 * hue, saturation, and lightness (HSL) color model.
 *
 * @param r Red component in range [0, 255].
 * @param g Green component in range [0, 255].
 * @param b Blue component in range [0, 255].
 * @param h Reference to store the computed hue in range [0, 360).
 * @param s Reference to store the computed saturation in range [0, 1].
 * @param l Reference to store the computed lightness in range [0, 1].
 */
void Image::RGBtoHSL(unsigned char r, unsigned char g, unsigned char b, float &h, float &s, float &l) {
    // Normalize RGB values to [0,1]
    float r_norm = r / 255.f;
    float g_norm = g / 255.f;
    float b_norm = b / 255.f;

    // Compute max, min, and Lightness
    float max_val = std::max({r_norm, g_norm, b_norm});
    float min_val = std::min({r_norm, g_norm, b_norm});
    float delta = max_val - min_val;

    // Compute Lightness
    l = (max_val + min_val) / 2.f;

    // Compute Saturation
    if (delta == 0) {
        s = 0;  // Grayscale
        h = 0;  // Undefined hue, set to 0 by convention
    } else {
        s = (l > 0.5f) ? delta / (2.f - max_val - min_val) : delta / (max_val + min_val);

        // Compute Hue
        if (max_val == r_norm)
            h = 60.f * fmod(((g_norm - b_norm) / delta), 6.f);
        else if (max_val == g_norm)
            h = 60.f * (((b_norm - r_norm) / delta) + 2.f);
        else  // max_val == b_norm
            h = 60.f * (((r_norm - g_norm) / delta) + 4.f);

        if (h < 0)
            h += 360.f;
    }
}

/**
 * @brief Converts an HSL color to RGB.
 *
 * Converts the given hue, saturation, and lightness (HSL) color model back to 
 * red, green, and blue (RGB) values.
 *
 * @param h Hue in range [0, 360).
 * @param s Saturation in range [0, 1].
 * @param l Lightness in range [0, 1].
 * @param r Reference to store the computed red component in range [0, 255].
 * @param g Reference to store the computed green component in range [0, 255].
 * @param b Reference to store the computed blue component in range [0, 255].
 */
void Image::HSLtoRGB(float h, float s, float l, unsigned char &r, unsigned char &g, unsigned char &b) {
    float c = (1 - fabs(2 * l - 1)) * s; // Chroma
    float h_prime = h / 60.f;
    float x = c * (1 - fabs(fmod(h_prime, 2) - 1));

    float r1, g1, b1;
    if (h_prime >= 0 && h_prime < 1) {
        r1 = c; g1 = x; b1 = 0;
    } else if (h_prime >= 1 && h_prime < 2) {
        r1 = x; g1 = c; b1 = 0;
    } else if (h_prime >= 2 && h_prime < 3) {
        r1 = 0; g1 = c; b1 = x;
    } else if (h_prime >= 3 && h_prime < 4) {
        r1 = 0; g1 = x; b1 = c;
    } else if (h_prime >= 4 && h_prime < 5) {
        r1 = x; g1 = 0; b1 = c;
    } else if (h_prime >= 5 && h_prime < 6) {
        r1 = c; g1 = 0; b1 = x;
    } else {
        r1 = 0; g1 = 0; b1 = 0;
    }

    float m = l - c / 2.f;
    r = static_cast<unsigned char>(std::round((r1 + m) * 255));
    g = static_cast<unsigned char>(std::round((g1 + m) * 255));
    b = static_cast<unsigned char>(std::round((b1 + m) * 255));
}

/**
 * @brief Converts the entire image to the HSL color space.
 *
 * Each pixel's RGB values are transformed into HSL format. 
 * The hue is scaled to [0, 255] for storage.
 *
 * @return A new Image object in HSL color space.
 */
Image Image::toHSL() const {
    if (channels_ < 3) {
        std::cerr << "Error: Image does not have enough color channels for HSL conversion!" << std::endl;
        return *this;
    }

    int imageSize = width_ * height_ * channels_;
    unsigned char* hslData = new unsigned char[imageSize];

    for (int i = 0; i < width_ * height_; i++) {
        int index = i * channels_;

        unsigned char r = data_[index];
        unsigned char g = data_[index + 1];
        unsigned char b = data_[index + 2];

        float h, s, l;
        RGBtoHSL(r, g, b, h, s, l);

        hslData[index] = static_cast<unsigned char>(h / 360.0f * 255);  // Scale H to [0,255]
        hslData[index + 1] = static_cast<unsigned char>(s * 255);       // Scale S to [0,255]
        hslData[index + 2] = static_cast<unsigned char>(l * 255);       // Scale L to [0,255]

        if (channels_ == 4) {
            hslData[index + 3] = data_[index + 3];  // Preserve alpha
        }
    }

    return Image(hslData, width_, height_, channels_);
}

/**
 * @brief Converts the entire image from HSL to RGB.
 *
 * Each pixel's HSL values are transformed back into the RGB format.
 *
 * @return A new Image object in RGB color space.
 */
Image Image::fromHSL() const {
    if (channels_ < 3) {
        std::cerr << "Error: Image does not have enough color channels for RGB conversion!" << std::endl;
        return *this;
    }

    int imageSize = width_ * height_ * channels_;
    unsigned char* rgbData = new unsigned char[imageSize];

    for (int i = 0; i < width_ * height_; i++) {
        int index = i * channels_;

        float h = (data_[index] / 255.0f) * 360.0f;  // Convert H back to [0,360)
        float s = data_[index + 1] / 255.0f;         // Convert S back to [0,1]
        float l = data_[index + 2] / 255.0f;         // Convert L back to [0,1]

        unsigned char r, g, b;
        HSLtoRGB(h, s, l, r, g, b);

        rgbData[index] = r;
        rgbData[index + 1] = g;
        rgbData[index + 2] = b;

        if (channels_ == 4) {
            rgbData[index + 3] = data_[index + 3];  // Preserve alpha
        }
    }

    return Image(rgbData, width_, height_, channels_);
}