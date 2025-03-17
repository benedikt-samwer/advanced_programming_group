//#define STB_IMAGE_IMPLEMENTATION
//#define STB_IMAGE_WRITE_IMPLEMENTATION

#include "stb_image.h"
#include "stb_image_write.h"
#include "image.h"
#include "filter.h"
#include <iostream>
//test2
int main(int argc, char* argv[]) {
    // Define file paths
    const char* inputPath = "/Users/apple/Library/Mobile Documents/com~apple~CloudDocs/Studium/Imperial/advanced-programming-group-vincenty/Images/bourton.png";
    const char* outputPath = "sobel_output.png";

    // Load the image
    int width, height, channels;
    unsigned char* data = stbi_load(inputPath, &width, &height, &channels, 0);
    if (!data) {
        std::cerr << "Error: Could not load image at path: " << inputPath << std::endl;
        return 1;
    }

    std::cout << "Image loaded successfully: " << inputPath << std::endl;
    std::cout << "Size: " << width << " x " << height << " | Channels: " << channels << std::endl;

    // Create an Image object from the loaded data
    Image image(data, width, height, channels);

    // Create a Filter object and apply the Sobel filter
    Filter filter(image);
    Image sobelImage = filter.applySobelFilter();

    // Save the edge-detected image
    bool success = stbi_write_png(outputPath, 
                                  sobelImage.getWidth(), 
                                  sobelImage.getHeight(), 
                                  sobelImage.getChannels(), 
                                  sobelImage.getData(), 0);

    if (success) {
        std::cout << "Grey image saved successfully as: " << outputPath << std::endl;
    } else {
        std::cerr << "Error: Failed to save the output image." << std::endl;
    }

    // Free the original image memory
    stbi_image_free(data);
    return 0;
}
