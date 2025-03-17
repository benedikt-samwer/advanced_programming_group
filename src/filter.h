#ifndef FILTER_H
#define FILTER_H

#include <iostream>
#include <vector>
#include <cmath>
//#include "stb_image.h"
//#include "stb_image_write.h"
#include "image.h"

class Filter {
    public:
        Filter(const Image& image);
        ~Filter();
    
        Image grayscale();
        Image applyBrightness(int brightness);
        Image applyHistogramEqualization();
        Image applyThresholding(int threshold);
        Image applySaltPepperNoise(double noiseDensity);
        Image applyBoxBlur();
        Image applyGaussianBlur(double sigma);
        Image applyMedianBlur(int kernelSize);
        Image applySharpening();
    
        Image applySobelFilter();
        Image applyPrewittFilter();
        Image applyScharrFilter();
        Image applyRobertsCrossFilter();
    
    private:
        Image image_; // Store the original Image object.
    };


#endif
