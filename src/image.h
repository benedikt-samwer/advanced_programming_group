#ifndef IMAGE_H
#define IMAGE_H

#include <iostream>
#include <vector>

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
