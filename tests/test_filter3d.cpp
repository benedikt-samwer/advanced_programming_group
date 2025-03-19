#include "test_framework.h"
#include "filter3d.h"
#include "volume.h"
#include <filesystem>
#include <iostream>

// A helper to verify that a volume has the specified dimension.
static void TEST_ASSERT_VOLUME_DIM(const Volume& vol, int w, int h, int d, int c)
{
    TEST_ASSERT_EQUALS(w, vol.getWidth());
    TEST_ASSERT_EQUALS(h, vol.getHeight());
    TEST_ASSERT_EQUALS(d, vol.getDepth());
    TEST_ASSERT_EQUALS(c, vol.getChannels());
}

// Test: Apply 3D Median Blur to a volume loaded from a directory.
static void testMedianBlur3D()
{
    Volume vol;
    // Adjust the path/filenames to your actual data
    bool ok = vol.loadFromDirectory("Scans/TestVolume", /*firstIndex*/ 0, /*lastIndex*/ 1, ".png");
    TEST_ASSERT(ok);  

    // CHANGES HERE: Suppose your slices are actually 32×32 with 1 channel, and there are 2 slices total.
    // If they are color images with 3 channels, set '3' below. If they are 4-channel RGBA, use '4', etc.
    TEST_ASSERT_VOLUME_DIM(vol, 32, 32, 2, 1);

    // Data size check: 32 × 32 × 2 slices × 1 channel = 2048
    TEST_ASSERT_EQUALS((int)vol.getData().size(), 32*32*2*1);

    // Apply the median filter with kernelSize=3
    Filter3D filter;
    filter.applyMedianBlur(vol, 3, "test_output_median");

    // Optional: Further checks on the new data if you wish
    std::cout << "[testMedianBlur3D] Finished!\n";
}

// Test: Apply 3D Gaussian Blur to the same volume.
static void testGaussianBlur3D()
{
    Volume vol;
    bool ok = vol.loadFromDirectory("Scans/TestVolume", 0, 1, ".png");
    TEST_ASSERT(ok);

    // CHANGES HERE: Same dimension assumptions as above
    TEST_ASSERT_VOLUME_DIM(vol, 32, 32, 2, 1);
    TEST_ASSERT_EQUALS((int)vol.getData().size(), 32*32*2*1);

    Filter3D filter;
    filter.applyGaussianBlur(vol, 3, 1.0, "test_output_gaussian");

    // Optional: Additional checks on the blurred data
    std::cout << "[testGaussianBlur3D] Finished!\n";
}

int main()
{
    TestSuite filter3DSuite("Filter3D Tests");
    filter3DSuite.addTest("Median Blur 3D Test",    testMedianBlur3D);
    filter3DSuite.addTest("Gaussian Blur 3D Test",  testGaussianBlur3D);

    filter3DSuite.run();
    return filter3DSuite.getFailedCount();
}
