#include "test_framework.h"
#include "projection.h"
#include "slice.h"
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

static void testMaximumIntensityProjection(){
    Volume vol;
    bool ok = vol.loadFromDirectory("../../Scans/TestVolume", 0, 9, ".png");
    TEST_ASSERT(ok);

    TEST_ASSERT_VOLUME_DIM(vol, 32, 32, 10, 1);
    TEST_ASSERT_EQUALS((int)vol.getData().size(), 32*32*10*1);

    Image mip = Projection::maximumIntensityProjection(vol.getData(), 32, 32, 10, 1);
    TEST_ASSERT(mip.getWidth() == 32);
    TEST_ASSERT(mip.getHeight() == 32);

    std::cout << "[testMaximumIntensityProjection] Finished!\n";
}

static void testMinimumIntensityProjection(){
    Volume vol;
    bool ok = vol.loadFromDirectory("../../Scans/TestVolume", 0, 9, ".png");
    TEST_ASSERT(ok);

    TEST_ASSERT_VOLUME_DIM(vol, 32, 32, 10, 1);
    TEST_ASSERT_EQUALS((int)vol.getData().size(), 32*32*10*1);

    Image minip = Projection::minimumIntensityProjection(vol.getData(), 32, 32, 10, 1);
    TEST_ASSERT(minip.getWidth() == 32);
    TEST_ASSERT(minip.getHeight() == 32);

    std::cout << "[testMinimumIntensityProjection] Finished!\n";
}  

static void testAverageIntensityProjection(){
    Volume vol;
    bool ok = vol.loadFromDirectory("../../Scans/TestVolume", 0, 9, ".png");
    TEST_ASSERT(ok);

    TEST_ASSERT_VOLUME_DIM(vol, 32, 32, 10, 1);
    TEST_ASSERT_EQUALS((int)vol.getData().size(), 32*32*10*1);

    Image aip = Projection::averageIntensityProjection(vol.getData(), 32, 32, 10, 1);
    TEST_ASSERT(aip.getWidth() == 32);
    TEST_ASSERT(aip.getHeight() == 32);

    std::cout << "[testAverageIntensityProjection] Finished!\n";
}

static void testMedianIntensityProjection(){
    Volume vol;
    bool ok = vol.loadFromDirectory("../../Scans/TestVolume", 0, 9, ".png");
    TEST_ASSERT(ok);

    TEST_ASSERT_VOLUME_DIM(vol, 32, 32, 10, 1);
    TEST_ASSERT_EQUALS((int)vol.getData().size(), 32*32*10*1);

    Image mip = Projection::medianIntensityProjection(vol.getData(), 32, 32, 10, 1);
    TEST_ASSERT(mip.getWidth() == 32);
    TEST_ASSERT(mip.getHeight() == 32);

    std::cout << "[testMedianIntensityProjection] Finished!\n";
}

static void testXZSlice(){
    Volume vol;
    bool ok = vol.loadFromDirectory("../../Scans/TestVolume", 0, 9, ".png");
    TEST_ASSERT(ok);

    TEST_ASSERT_VOLUME_DIM(vol, 32, 32, 10, 1);
    TEST_ASSERT_EQUALS((int)vol.getData().size(), 32*32*10*1);

    int y = 16; // Midpoint slice
    Image xzSlice = Slice::xzSlice(vol.getData(), 32, 32, 10, 1, y);
    TEST_ASSERT(xzSlice.getWidth() == 32);
    TEST_ASSERT(xzSlice.getHeight() == 10);
    
    std::cout << "[testXZSlice] Finished!\n";
}

static void testYZSlice(){
    Volume vol;
    bool ok = vol.loadFromDirectory("../../Scans/TestVolume", 0, 9, ".png");
    TEST_ASSERT(ok);

    TEST_ASSERT_VOLUME_DIM(vol, 32, 32, 10, 1);
    TEST_ASSERT_EQUALS((int)vol.getData().size(), 32*32*10*1);

    int x = 16; // Midpoint slice
    Image yzSlice = Slice::yzSlice(vol.getData(), 32, 32, 10, 1, x);
    TEST_ASSERT(yzSlice.getWidth() == 32);
    TEST_ASSERT(yzSlice.getHeight() == 10);
    
    std::cout << "[testYZSlice] Finished!\n";
}


int main()
{
    TestSuite ProjectionSlicing3DSuite("Projection and Slicing Tests");
    ProjectionSlicing3DSuite.addTest("MaximumIntensityProjection",    testMaximumIntensityProjection);
    ProjectionSlicing3DSuite.addTest("MinimumIntensityProjection",    testMinimumIntensityProjection);
    ProjectionSlicing3DSuite.addTest("AverageIntensityProjection",    testAverageIntensityProjection);
    ProjectionSlicing3DSuite.addTest("MedianIntensityProjection",     testMedianIntensityProjection);
    ProjectionSlicing3DSuite.addTest("XZSlice",                       testXZSlice);
    ProjectionSlicing3DSuite.addTest("YZSlice",                       testYZSlice);

    ProjectionSlicing3DSuite.run();
    return ProjectionSlicing3DSuite.getFailedCount();
}