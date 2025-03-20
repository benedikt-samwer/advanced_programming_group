#include "test_framework.h"
#include "image.h"
#include <vector>
#include <cmath>
#include <iostream>
#include <sstream>

// Define an epsilon for floating-point comparisons
static const float EPSILON = 1e-3f;

// A helper to compare the pixel buffers
static void compareBuffer(const unsigned char* buffer1,
                          const unsigned char* buffer2,
                          int size)
{
    for (int i = 0; i < size; i++) {
        // Compare as int to avoid char vs. char ambiguity
        TEST_ASSERT_EQUALS(static_cast<int>(buffer1[i]),
                           static_cast<int>(buffer2[i]));
    }
}

// Test: Verify getters for Image class.
void testGetters()
{
    // Create an image with one pixel (RGB): {100, 150, 200}
    std::vector<unsigned char> data = { 100, 150, 200 };
    int width = 1, height = 1, channels = 3;
    Image img(data.data(), width, height, channels);

    TEST_ASSERT_EQUALS(width,    img.getWidth());
    TEST_ASSERT_EQUALS(height,   img.getHeight());
    TEST_ASSERT_EQUALS(channels, img.getChannels());

    // Compare image data element by element
    compareBuffer(data.data(), img.getData(), width * height * channels);
}

// Test: Validate RGB to HSV conversion for known colors.
void testRGBtoHSV()
{
    float h, s, v;
    // Red: (255,0,0) -> Expected: h = 0, s = 1, v = 1
    Image::RGBtoHSV(255, 0, 0, h, s, v);
    TEST_ASSERT_DOUBLES_EQUAL(0.0f,   h, EPSILON);
    TEST_ASSERT_DOUBLES_EQUAL(1.0f,   s, EPSILON);
    TEST_ASSERT_DOUBLES_EQUAL(1.0f,   v, EPSILON);

    // Green: (0,255,0) -> Expected: h = 120, s = 1, v = 1
    Image::RGBtoHSV(0, 255, 0, h, s, v);
    TEST_ASSERT_DOUBLES_EQUAL(120.0f, h, EPSILON);
    TEST_ASSERT_DOUBLES_EQUAL(1.0f,   s, EPSILON);
    TEST_ASSERT_DOUBLES_EQUAL(1.0f,   v, EPSILON);

    // Blue: (0,0,255) -> Expected: h = 240, s = 1, v = 1
    Image::RGBtoHSV(0, 0, 255, h, s, v);
    TEST_ASSERT_DOUBLES_EQUAL(240.0f, h, EPSILON);
    TEST_ASSERT_DOUBLES_EQUAL(1.0f,   s, EPSILON);
    TEST_ASSERT_DOUBLES_EQUAL(1.0f,   v, EPSILON);
}

// Test: Validate HSV to RGB conversion for known values.
void testHSVtoRGB()
{
    unsigned char r, g, b;
    // Red: HSV(0,1,1) -> Expected RGB: (255, 0, 0)
    Image::HSVtoRGB(0.0f, 1.0f, 1.0f, r, g, b);
    TEST_ASSERT_EQUALS(255, r);
    TEST_ASSERT_EQUALS(0,   g);
    TEST_ASSERT_EQUALS(0,   b);

    // Green: HSV(120,1,1) -> Expected RGB: (0, 255, 0)
    Image::HSVtoRGB(120.0f, 1.0f, 1.0f, r, g, b);
    TEST_ASSERT_EQUALS(0,   r);
    TEST_ASSERT_EQUALS(255, g);
    TEST_ASSERT_EQUALS(0,   b);

    // Blue: HSV(240,1,1) -> Expected RGB: (0, 0, 255)
    Image::HSVtoRGB(240.0f, 1.0f, 1.0f, r, g, b);
    TEST_ASSERT_EQUALS(0,   r);
    TEST_ASSERT_EQUALS(0,   g);
    TEST_ASSERT_EQUALS(255, b);
}

// Test: Round-trip conversion from RGB -> HSV -> RGB.
void testHSVConversionRoundTrip()
{
    // Create an image with two pixels (red and green)
    std::vector<unsigned char> data = {
        255, 0, 0,   // Red
        0, 255, 0    // Green
    };
    int width = 2, height = 1, channels = 3;
    Image img(data.data(), width, height, channels);

    Image hsvImg = img.toHSV();
    Image rgbImg = hsvImg.fromHSV();
    // The round-trip data should be close to the original
    const unsigned char* rgbData = rgbImg.getData();

    // Allow a difference of <= 1 in any channel for rounding
    for (int i = 0; i < width * height * channels; i++) {
        TEST_ASSERT(std::abs((int)data[i] - (int)rgbData[i]) <= 1);
    }
}

// Test: Validate RGB to HSL conversion for known colors.
void testRGBtoHSL()
{
    float h, s, l;
    // Red: (255,0,0) -> Expected HSL: h = 0, s = 1, l = 0.5
    Image::RGBtoHSL(255, 0, 0, h, s, l);
    TEST_ASSERT_DOUBLES_EQUAL(0.0f,   h, EPSILON);
    TEST_ASSERT_DOUBLES_EQUAL(1.0f,   s, EPSILON);
    TEST_ASSERT_DOUBLES_EQUAL(0.5f,   l, EPSILON);

    // Green: (0,255,0) -> Expected HSL: h = 120, s = 1, l = 0.5
    Image::RGBtoHSL(0, 255, 0, h, s, l);
    TEST_ASSERT_DOUBLES_EQUAL(120.0f, h, EPSILON);
    TEST_ASSERT_DOUBLES_EQUAL(1.0f,   s, EPSILON);
    TEST_ASSERT_DOUBLES_EQUAL(0.5f,   l, EPSILON);

    // Blue: (0,0,255) -> Expected HSL: h = 240, s = 1, l = 0.5
    Image::RGBtoHSL(0, 0, 255, h, s, l);
    TEST_ASSERT_DOUBLES_EQUAL(240.0f, h, EPSILON);
    TEST_ASSERT_DOUBLES_EQUAL(1.0f,   s, EPSILON);
    TEST_ASSERT_DOUBLES_EQUAL(0.5f,   l, EPSILON);
}

// Test: Validate HSL to RGB conversion for known values.
void testHSLtoRGB()
{
    unsigned char r, g, b;
    // Red: HSL(0,1,0.5) -> Expected RGB: (255, 0, 0)
    Image::HSLtoRGB(0.0f, 1.0f, 0.5f, r, g, b);
    TEST_ASSERT_EQUALS(255, r);
    TEST_ASSERT_EQUALS(0,   g);
    TEST_ASSERT_EQUALS(0,   b);

    // Green: HSL(120,1,0.5) -> Expected RGB: (0, 255, 0)
    Image::HSLtoRGB(120.0f, 1.0f, 0.5f, r, g, b);
    TEST_ASSERT_EQUALS(0,   r);
    TEST_ASSERT_EQUALS(255, g);
    TEST_ASSERT_EQUALS(0,   b);

    // Blue: HSL(240,1,0.5) -> Expected RGB: (0, 0, 255)
    Image::HSLtoRGB(240.0f, 1.0f, 0.5f, r, g, b);
    TEST_ASSERT_EQUALS(0,   r);
    TEST_ASSERT_EQUALS(0,   g);
    TEST_ASSERT_EQUALS(255, b);
}

// Test: Round-trip conversion from RGB -> HSL -> RGB.
void testHSLConversionRoundTrip()
{
    // Create an image with two pixels (red and blue)
    std::vector<unsigned char> data = {
        255, 0, 0,   // Red
        0, 0, 255    // Blue
    };
    int width = 2, height = 1, channels = 3;
    Image img(data.data(), width, height, channels);

    Image hslImg = img.toHSL();
    Image rgbImg = hslImg.fromHSL();
    const unsigned char* rgbData = rgbImg.getData();

    // Allow for minor rounding differences (difference <= 1)
    for (int i = 0; i < width * height * channels; i++) {
        TEST_ASSERT(std::abs((int)data[i] - (int)rgbData[i]) <= 1);
    }
}

int main()
{
    TestSuite imageSuite("Image Tests");

    imageSuite.addTest("Getters Test",                   testGetters);
    imageSuite.addTest("RGB to HSV Conversion Test",     testRGBtoHSV);
    imageSuite.addTest("HSV to RGB Conversion Test",     testHSVtoRGB);
    imageSuite.addTest("HSV Conversion Round Trip Test", testHSVConversionRoundTrip);
    imageSuite.addTest("RGB to HSL Conversion Test",     testRGBtoHSL);
    imageSuite.addTest("HSL to RGB Conversion Test",     testHSLtoRGB);
    imageSuite.addTest("HSL Conversion Round Trip Test", testHSLConversionRoundTrip);

    imageSuite.run();
    return imageSuite.getFailedCount();
}
