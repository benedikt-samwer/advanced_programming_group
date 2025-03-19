#include "test_framework.h"
#include "filter.h"
#include "image.h"
#include <vector>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <algorithm>

// A helper to compare raw image data to a std::vector<byte>:
static void compareImageData(const Image& img,
                             const std::vector<unsigned char>& expected)
{
    const unsigned char* actual = img.getData();
    int size = img.getWidth() * img.getHeight() * img.getChannels();
    TEST_ASSERT_EQUALS(size, (int)expected.size());
    for (int i = 0; i < size; i++) {
        TEST_ASSERT_EQUALS((int)expected[i], (int)actual[i]);
    }
}

// Test: Grayscale conversion should produce a 1-channel image with correct luminance.
void testGrayscale() {
    // Create a 1x1 RGB image with pixel (100,150,200)
    std::vector<unsigned char> data = { 100, 150, 200 };
    Image img(data.data(), 1, 1, 3);
    Filter filter(img);

    // Apply grayscale (which returns a new Image)
    Image grayImg = filter.grayscale();

    // The grayscale image should have 1 channel
    TEST_ASSERT_EQUALS(1, grayImg.getChannels());
    TEST_ASSERT_EQUALS(1, grayImg.getWidth());
    TEST_ASSERT_EQUALS(1, grayImg.getHeight());

    // Expected gray = round(0.2126*100 + 0.7152*150 + 0.0722*200) = ~143
    const unsigned char* gData = grayImg.getData();
    int grayValue = gData[0];
    // Allow a small margin due to rounding
    TEST_ASSERT(std::abs(grayValue - 143) <= 1);
}

// Test: applyBrightness increases and decreases pixel values correctly (with clamping).
void testApplyBrightness() {
    // 1) Brightness increase: {240,10,200} with +20 => {255,30,220}
    {
        std::vector<unsigned char> data1 = { 240, 10, 200 };
        Image img1(data1.data(), 1, 1, 3);
        Filter filter1(img1);

        Image brightened1 = filter1.applyBrightness(20);

        // Compare result with expected
        std::vector<unsigned char> expected1 = { 255, 30, 220 };
        compareImageData(brightened1, expected1);
    }

    // 2) Brightness decrease: {10,50,100} with -20 => {0,30,80}
    {
        std::vector<unsigned char> data2 = { 10, 50, 100 };
        Image img2(data2.data(), 1, 1, 3);
        Filter filter2(img2);

        Image brightened2 = filter2.applyBrightness(-20);

        // Compare result with expected
        std::vector<unsigned char> expected2 = { 0, 30, 80 };
        compareImageData(brightened2, expected2);
    }
}

// Test: Histogram Equalization on a two-pixel image (dark and bright).
void testApplyHistogramEqualization() {
    // Two pixels: dark (10) and bright (200) => in color, code modifies V channel in HSV
    std::vector<unsigned char> data = {
        10, 10, 10,   // Pixel 1
        200, 200, 200 // Pixel 2
    };
    Image img(data.data(), 2, 1, 3);
    Filter filter(img);

    // In the new code, there's no colorSpace param for equalization
    Image eqImg = filter.applyHistogramEqualization();

    // eqImg should have the same dimensions/channels, but the dark pixel ~0, bright pixel ~255 in each channel
    const unsigned char* result = eqImg.getData();
    // 3 channels for first pixel => indices [0,1,2]
    // 3 channels for second pixel => indices [3,4,5]
    for (int i = 0; i < 3; i++) {
        TEST_ASSERT(std::abs(result[i] - 0) <= 1);       // first pixel near 0
        TEST_ASSERT(std::abs(result[i + 3] - 255) <= 1); // second pixel near 255
    }
}

// Test: Thresholding on a 2x1 grayscale-like image.
void testApplyThresholding() {
    // Create a 2x1 image with pixel1 (150,150,150) and pixel2 (50,50,50)
    std::vector<unsigned char> data = {
        150, 150, 150,  // Pixel 1 (above threshold)
        50,  50,  50    // Pixel 2 (below threshold)
    };
    Image img(data.data(), 2, 1, 3);
    Filter filter(img);

    // The new code signature is: applyThresholding(int threshold, const std::string& colorSpace)
    Image threshImg = filter.applyThresholding(100, "HSV");

    // Expect: pixel1 => white (255,255,255), pixel2 => black (0,0,0)
    const unsigned char* result = threshImg.getData();
    // For Pixel 1
    for (int i = 0; i < 3; i++) {
        TEST_ASSERT_EQUALS(255, result[i]);
    }
    // For Pixel 2
    for (int i = 3; i < 6; i++) {
        TEST_ASSERT_EQUALS(0, result[i]);
    }
}


// Test: Box blur on a constant image should leave pixel values unchanged (for a 3x3 filled with 50).
void testApplyBoxBlur() {
    std::vector<unsigned char> data(3 * 3 * 3, 50); // 3x3, each pixel = (50,50,50)
    Image img(data.data(), 3, 3, 3);
    Filter filter(img);

    Image blurred = filter.applyBoxBlur(3);

    // All pixels should remain 50
    const unsigned char* result = blurred.getData();
    int size = 3 * 3 * 3;
    for (int i = 0; i < size; i++) {
        TEST_ASSERT_EQUALS(50, (int)result[i]);
    }
}

// Test: Gaussian blur on a constant image should leave pixel values unchanged.
void testApplyGaussianBlur() {
    std::vector<unsigned char> data(3 * 3 * 3, 100);
    Image img(data.data(), 3, 3, 3);
    Filter filter(img);

    Image blurred = filter.applyGaussianBlur(3, 1.0);

    // All pixels should remain 100
    const unsigned char* result = blurred.getData();
    int size = 3 * 3 * 3;
    for (int i = 0; i < size; i++) {
        TEST_ASSERT_EQUALS(100, (int)result[i]);
    }
}

// Test: Median blur on a constant image should leave pixel values unchanged.
void testApplyMedianBlur() {
    std::vector<unsigned char> data(3 * 3 * 3, 75);
    Image img(data.data(), 3, 3, 3);
    Filter filter(img);

    Image blurred = filter.applyMedianBlur(3);

    // All pixels should remain 75
    const unsigned char* result = blurred.getData();
    int size = 3 * 3 * 3;
    for (int i = 0; i < size; i++) {
        TEST_ASSERT_EQUALS(75, (int)result[i]);
    }
}

// Test: Sharpening a constant image should leave pixel values unchanged.
void testApplySharpening() {
    std::vector<unsigned char> data(3 * 3 * 3, 120);
    Image img(data.data(), 3, 3, 3);
    Filter filter(img);

    Image sharpened = filter.applySharpening();
    const unsigned char* result = sharpened.getData();
    int size = 3 * 3 * 3;

    for (int i = 0; i < size; i++) {
        TEST_ASSERT_EQUALS(120, (int)result[i]);
    }
}

// Test: Sobel edge detection on a constant image => single-channel all zeros.
void testApplySobelFilter() {
    std::vector<unsigned char> data(3 * 3 * 3, 100);
    Image img(data.data(), 3, 3, 3);
    Filter filter(img);

    Image edges = filter.applySobelFilter();
    TEST_ASSERT_EQUALS(1, edges.getChannels());
    const unsigned char* outData = edges.getData();
    int size = 3 * 3; // single channel now

    for (int i = 0; i < size; i++) {
        TEST_ASSERT_EQUALS(0, (int)outData[i]);
    }
}

// Test: Prewitt edge detection on a constant image => single-channel all zeros.
void testApplyPrewittFilter() {
    std::vector<unsigned char> data(3 * 3 * 3, 100);
    Image img(data.data(), 3, 3, 3);
    Filter filter(img);

    Image edges = filter.applyPrewittFilter();
    TEST_ASSERT_EQUALS(1, edges.getChannels());
    const unsigned char* outData = edges.getData();
    int size = 3 * 3;

    for (int i = 0; i < size; i++) {
        TEST_ASSERT_EQUALS(0, (int)outData[i]);
    }
}

// Test: Scharr edge detection on a constant image => single-channel all zeros.
void testApplyScharrFilter() {
    std::vector<unsigned char> data(3 * 3 * 3, 100);
    Image img(data.data(), 3, 3, 3);
    Filter filter(img);

    Image edges = filter.applyScharrFilter();
    TEST_ASSERT_EQUALS(1, edges.getChannels());
    const unsigned char* outData = edges.getData();
    int size = 3 * 3;

    for (int i = 0; i < size; i++) {
        TEST_ASSERT_EQUALS(0, (int)outData[i]);
    }
}

// Test: Roberts Cross edge detection on a constant image => single-channel all zeros.
void testApplyRobertsCrossFilter() {
    std::vector<unsigned char> data(3 * 3 * 3, 100);
    Image img(data.data(), 3, 3, 3);
    Filter filter(img);

    Image edges = filter.applyRobertsCrossFilter();
    TEST_ASSERT_EQUALS(1, edges.getChannels());
    const unsigned char* outData = edges.getData();
    int size = 3 * 3;

    for (int i = 0; i < size; i++) {
        TEST_ASSERT_EQUALS(0, (int)outData[i]);
    }
}

int main() {
    TestSuite filterSuite("Filter Tests");

    filterSuite.addTest("Grayscale Test", testGrayscale);
    filterSuite.addTest("Brightness Test", testApplyBrightness);
    filterSuite.addTest("Histogram Equalization Test", testApplyHistogramEqualization);
    filterSuite.addTest("Thresholding Test", testApplyThresholding);
    filterSuite.addTest("Box Blur Test", testApplyBoxBlur);
    filterSuite.addTest("Gaussian Blur Test", testApplyGaussianBlur);
    filterSuite.addTest("Median Blur Test", testApplyMedianBlur);
    filterSuite.addTest("Sharpening Test", testApplySharpening);
    filterSuite.addTest("Sobel Edge Detection Test", testApplySobelFilter);
    filterSuite.addTest("Prewitt Edge Detection Test", testApplyPrewittFilter);
    filterSuite.addTest("Scharr Edge Detection Test", testApplyScharrFilter);
    filterSuite.addTest("Roberts Cross Edge Detection Test", testApplyRobertsCrossFilter);

    filterSuite.run();
    return filterSuite.getFailedCount();
}
