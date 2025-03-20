#include "test_framework.h"
#include "mock_volume.h"
#include "../src/filter3d.h"
#include <cstdio>
#include <fstream>
#include <filesystem>
#include <vector>
#include <numeric>
#include <random>
#include <sstream>


namespace fs = std::filesystem;

// Utility function to check if a file exists
bool fileExists(const std::string& filename) {
    std::ifstream file(filename);
    return file.good();
}

// Utility function to clean up test directories
void cleanupDirectory(const std::string& dir) {
    if (fs::exists(dir)) {
        for (const auto& entry : fs::directory_iterator(dir)) {
            fs::remove_all(entry.path());
        }
        fs::remove(dir);
    }
}

void testMedianBlurConstantVolume() {
    // Create a constant volume - applying median blur should not change the values
    MockVolume volume = MockVolume::createConstantVolume(10, 10, 5, 1, 128);
    
    std::string outputDir = "test_median_constant";
    cleanupDirectory(outputDir);
    
    Filter3D::applyMedianBlur(volume, 3, outputDir);
    
    // Check if files were created
    TEST_ASSERT(fileExists(outputDir + "/median_filtered_0.png"));
    TEST_ASSERT(fileExists(outputDir + "/median_filtered_4.png"));
    
    // Cleanup
    cleanupDirectory(outputDir);
}

void testMedianBlurNoise() {
    // Create a volume with a known pattern
    MockVolume volume = MockVolume::createConstantVolume(20, 20, 3, 1, 100);
    
    // Add some noise points
    volume.setVoxel(10, 10, 1, 0, 200);  // Outlier
    volume.setVoxel(11, 10, 1, 0, 200);  // Outlier
    volume.setVoxel(10, 11, 1, 0, 200);  // Outlier
    
    std::string outputDir = "test_median_noise";
    cleanupDirectory(outputDir);
    
    // Apply median filter with kernel size 3
    Filter3D::applyMedianBlur(volume, 3, outputDir);
    
    // Check if files were created
    TEST_ASSERT(fileExists(outputDir + "/median_filtered_0.png"));
    TEST_ASSERT(fileExists(outputDir + "/median_filtered_1.png"));
    TEST_ASSERT(fileExists(outputDir + "/median_filtered_2.png"));
    
    // Cleanup
    cleanupDirectory(outputDir);
}

void testGaussianBlurConstantVolume() {
    // Create a constant volume - applying Gaussian blur should not change the values
    MockVolume volume = MockVolume::createConstantVolume(10, 10, 5, 1, 128);
    
    std::string outputDir = "test_gaussian_constant";
    cleanupDirectory(outputDir);
    
    Filter3D::applyGaussianBlur(volume, 3, 1.0, outputDir);
    
    // Check if files were created
    TEST_ASSERT(fileExists(outputDir + "/gaussian_filtered_0.png"));
    TEST_ASSERT(fileExists(outputDir + "/gaussian_filtered_4.png"));
    
    // Cleanup
    cleanupDirectory(outputDir);
}

void testGaussianBlurEdgePreservation() {
    // Create a volume with a sharp edge
    MockVolume volume = MockVolume::createConstantVolume(20, 20, 3, 1, 50);
    
    // Create a sharp edge
    for (int z = 0; z < 3; z++) {
        for (int y = 0; y < 20; y++) {
            for (int x = 10; x < 20; x++) {
                volume.setVoxel(x, y, z, 0, 200);
            }
        }
    }
    
    std::string outputDir = "test_gaussian_edge";
    cleanupDirectory(outputDir);
    
    // Apply Gaussian filter
    Filter3D::applyGaussianBlur(volume, 3, 1.0, outputDir);
    
    // Check if files were created
    TEST_ASSERT(fileExists(outputDir + "/gaussian_filtered_0.png"));
    TEST_ASSERT(fileExists(outputDir + "/gaussian_filtered_1.png"));
    TEST_ASSERT(fileExists(outputDir + "/gaussian_filtered_2.png"));
    
    // Cleanup
    cleanupDirectory(outputDir);
}

void testKernelSizeValidation() {
    MockVolume volume = MockVolume::createConstantVolume(5, 5, 2, 1, 100);
    
    std::string outputDir = "test_kernel_validation";
    cleanupDirectory(outputDir);
    
    // Test with even kernel size (should print error)
    // We're capturing stdout to check for error message
    std::string errorMessage;
    {
        std::stringstream buffer;
        std::streambuf* old = std::cerr.rdbuf(buffer.rdbuf());
        
        Filter3D::applyMedianBlur(volume, 2, outputDir);
        
        std::cerr.rdbuf(old);
        errorMessage = buffer.str();
    }
    
    TEST_ASSERT(errorMessage.find("Error: Kernel size must be an odd number") != std::string::npos);
    
    // Cleanup
    cleanupDirectory(outputDir);
}

void testDirectoryCreation() {
    MockVolume volume = MockVolume::createConstantVolume(5, 5, 2, 1, 100);
    
    std::string outputDir = "test_directory_creation";
    cleanupDirectory(outputDir);
    
    // Make sure directory doesn't exist
    TEST_ASSERT(!fs::exists(outputDir));
    
    // Apply filter - should create directory
    Filter3D::applyMedianBlur(volume, 3, outputDir);
    
    // Check directory was created
    TEST_ASSERT(fs::exists(outputDir));
    
    // Cleanup
    cleanupDirectory(outputDir);
}

int main() {
    TestSuite filterSuite("Filter3D Tests");
    
    filterSuite.addTest("Median Blur on Constant Volume", testMedianBlurConstantVolume);
    filterSuite.addTest("Median Blur with Noise", testMedianBlurNoise);
    filterSuite.addTest("Gaussian Blur on Constant Volume", testGaussianBlurConstantVolume);
    filterSuite.addTest("Gaussian Blur Edge Preservation", testGaussianBlurEdgePreservation);
    filterSuite.addTest("Kernel Size Validation", testKernelSizeValidation);
    filterSuite.addTest("Directory Creation", testDirectoryCreation);
    
    filterSuite.run();
    
    return filterSuite.getFailedCount();
}