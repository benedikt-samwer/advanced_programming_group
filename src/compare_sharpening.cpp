#include <iostream>
#include <opencv2/opencv.hpp>
#include "image.h"
#include "filter.h"

void compareImages(const cv::Mat& img1, const cv::Mat& img2, const std::string& outputPath) {
    if (img1.size() != img2.size() || img1.channels() != img2.channels()) {
        std::cerr << "Error: Images have different dimensions or channels!" << std::endl;
        return;
    }

    // Compute absolute difference
    cv::Mat diff;
    cv::absdiff(img1, img2, diff);

    // Compute mean squared error
    cv::Scalar mse = cv::mean(diff);
    std::cout << "Mean Absolute Error per Channel: " << mse << std::endl;

    // Save the difference image
    cv::imwrite(outputPath, diff);
    std::cout << "Difference image saved as: " << outputPath << std::endl;
}

int main() {
    // Load original image using OpenCV
    cv::Mat original = cv::imread("../Images/gracehopper.png", cv::IMREAD_COLOR);
    if (original.empty()) {
        std::cerr << "Error loading image with OpenCV!" << std::endl;
        return -1;
    }

    // Load original image using your implementation
    int w = original.cols, h = original.rows, c = original.channels();
    Image inputImage(original.data, w, h, c);
    Filter myFilter(inputImage);

    // Apply your sharpening filter
    Image mySharpened = myFilter.applySharpening();
    cv::Mat mySharpenedMat(h, w, CV_8UC3, mySharpened.getData());

    // Apply OpenCV's sharpening filter
    cv::Mat kernel = (cv::Mat_<float>(3,3) <<
                      0,  -1,  0,
                      -1,  5, -1,
                      0,  -1,  0);
    cv::Mat opencvSharpened;
    cv::filter2D(original, opencvSharpened, -1, kernel);

    // Save both results
    cv::imwrite("my_sharpened.png", mySharpenedMat);
    cv::imwrite("opencv_sharpened.png", opencvSharpened);

    std::cout << "My sharpened image saved as: my_sharpened.png" << std::endl;
    std::cout << "OpenCV sharpened image saved as: opencv_sharpened.png" << std::endl;

    // Compare results
    compareImages(mySharpenedMat, opencvSharpened, "difference.png");

    return 0;
}
