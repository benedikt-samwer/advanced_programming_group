/**
 * @file image.h
 * @brief Definition of the Image class for handling image data and color conversions.
 *
 * This file declares the Image class, which provides functionalities for:
 * - Managing image data (allocation, copying, and destruction).
 * - Retrieving image properties (width, height, channels).
 * - Performing RGB-to-HSV and HSV-to-RGB color conversions.
 * - Performing RGB-to-HSL and HSL-to-RGB color conversions.
 * - Converting images between RGB, HSV, and HSL color spaces.
 *
 * This class supports image manipulation and transformation commonly used in
 * image processing applications.
 *
 * @author [Your Name]
 * @date [YYYY-MM-DD]
 */

#ifndef IMAGE_H
#define IMAGE_H

#include <iostream>
#include <vector>

/**
 * @class Image
 * @brief A class for handling and manipulating image data.
 *
 * The Image class provides methods for storing, copying, and transforming image data.
 * It supports color space conversions between RGB, HSV, and HSL.
 */
class Image {
public:
    // Constructors and Destructor
    Image(unsigned char* data, int width, int height, int channels);
    Image(const Image& other); // Copy constructor
    Image& operator=(const Image& other); // Assignment operator
    ~Image();

    // Getters
    unsigned char* getData() const;
    int getWidth() const;
    int getHeight() const;
    int getChannels() const;

    // Conversion functions: 
    // RGB values are in [0,255]. HSV: h in [0,360), s and v in [0,1]
    static void RGBtoHSV(unsigned char r, unsigned char g, unsigned char b, float &h, float &s, float &v);
    static void HSVtoRGB(float h, float s, float v, unsigned char &r, unsigned char &g, unsigned char &b);
    Image toHSV() const;
    Image fromHSV() const;
    static void RGBtoHSL(unsigned char r, unsigned char g, unsigned char b, float &h, float &s, float &v);
    static void HSLtoRGB(float h, float s, float v, unsigned char &r, unsigned char &g, unsigned char &b);
    Image toHSL() const;
    Image fromHSL() const;

private:
    unsigned char* data_;
    int width_;
    int height_;
    int channels_;
};

#endif // IMAGE_H
