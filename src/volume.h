/**
 * @file volume.h
 * @brief Defines the Volume class for handling 3D volumetric data.
 *
 * This header file declares the `Volume` class, which manages 3D volumetric data 
 * by loading slices from a directory, storing them as a volume, and providing
 * methods for extracting 2D slices.
 *
 * The class supports:
 * - Loading 3D volume data from a directory of images.
 * - Extracting **XZ** and **YZ** slices as 2D images.
 * - Accessing and modifying the volume's data.
 *
 * @author [Your Name]
 * @date [YYYY-MM-DD]
 */

#ifndef VOLUME_H
#define VOLUME_H

#include <vector>
#include <string>
#include "image.h"

/**
 * @class Volume
 * @brief Manages 3D volumetric data from image slices.
 *
 * The `Volume` class represents a 3D dataset that consists of multiple 2D image slices.
 * It provides functionality to load a volume from image files, retrieve 2D slices, and 
 * modify the underlying voxel data.
 */
class Volume {
public:
    Volume() = default;
    bool loadFromDirectory(const std::string& directory, int firstIndex = -1, int lastIndex = -1, const std::string& extension = ".png"); // extension
    
    int getWidth() const { return width; }
    int getHeight() const { return height; }
    int getDepth() const { return depth; }
    int getChannels() const { return channels; }
    
    const std::vector<unsigned char>& getData() const { return data; }

    // Add this declaration:
    void setData(const std::vector<unsigned char>& newData);

    // Add slice methods that return Image objects
    Image sliceXZ(int y) const;
    Image sliceYZ(int x) const;
private:
    int width = 0, height = 0, depth = 0, channels = 0;
    std::vector<unsigned char> data;
};

#endif // VOLUME_H
