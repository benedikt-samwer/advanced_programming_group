#ifndef IMAGE_H
#define IMAGE_H

#include <iostream>

class Image {
public:
    Image(unsigned char* data, int width, int height, int channels);
    Image(const Image& other); // Copy constructor
    Image& operator=(const Image& other); // Assignment operator
    ~Image();

    unsigned char* getData() const;
    int getWidth() const;
    int getHeight() const;
    int getChannels() const;

private:
    unsigned char* data_;
    int width_;
    int height_;
    int channels_;
};

#endif // IMAGE_H
