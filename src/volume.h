#ifndef VOLUME_H
#define VOLUME_H

#include <vector>
#include <string>
#include "image.h"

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
