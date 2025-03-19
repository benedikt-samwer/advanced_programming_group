#ifndef SLICE_H
#define SLICE_H

#include "image.h" // Include Image.h

class Slice {
public:
    static Image xzSlice(const std::vector<unsigned char>& data, int width, int height, int depth, int channels, int y);
    static Image yzSlice(const std::vector<unsigned char>& data, int width, int height, int depth, int channels, int x);
};

#endif // SLICE_H