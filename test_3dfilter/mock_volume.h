#ifndef MOCK_VOLUME_H
#define MOCK_VOLUME_H

#include "../src/volume.h"
#include <vector>
#include <iostream>
#include <algorithm>


class MockVolume : public Volume {
private:
    int width;
    int height;
    int depth;
    int channels;
    std::vector<unsigned char> data;

public:
    MockVolume(int w, int h, int d, int c) : width(w), height(h), depth(d), channels(c) {
        // Initialize with a pattern for testing
        data.resize(w * h * d * c);
        for (size_t i = 0; i < data.size(); ++i) {
            data[i] = static_cast<unsigned char>(i % 255);
        }
    }

    // Override base class methods
    int getWidth() const override { return width; }
    int getHeight() const override { return height; }
    int getDepth() const override { return depth; }
    int getChannels() const override { return channels; }
    const std::vector<unsigned char>& getData() const override { return data; }
    std::vector<unsigned char>& getData() { return data; }

    // Create a constant value volume for easy testing
    static MockVolume createConstantVolume(int w, int h, int d, int c, unsigned char value) {
        MockVolume volume(w, h, d, c);
        for (auto& elem : volume.data) {
            elem = value;
        }
        return volume;
    }

    // Create a volume with specific pattern for testing filters
    static MockVolume createTestPattern(int w, int h, int d, int c) {
        MockVolume volume(w, h, d, c);
        
        // Create a test pattern - in this case, a simple gradient
        for (int z = 0; z < d; ++z) {
            for (int y = 0; y < h; ++y) {
                for (int x = 0; x < w; ++x) {
                    for (int ch = 0; ch < c; ++ch) {
                        int index = ((z * h + y) * w + x) * c + ch;
                        volume.data[index] = (x + y + z) % 255;
                    }
                }
            }
        }
        
        return volume;
    }

    // Add noise to the volume for testing filters
    void addNoise(int amount) {
        for (auto& elem : data) {
            int noise = (rand() % (2 * amount + 1)) - amount;
            elem = static_cast<unsigned char>(std::clamp(static_cast<int>(elem) + noise, 0, 255));
        }
    }

    // Set a specific voxel value
    void setVoxel(int x, int y, int z, int ch, unsigned char value) {
        if (x >= 0 && x < width && y >= 0 && y < height && z >= 0 && z < depth && ch >= 0 && ch < channels) {
            int index = ((z * height + y) * width + x) * channels + ch;
            data[index] = value;
        }
    }

    // Get a specific voxel value
    unsigned char getVoxel(int x, int y, int z, int ch) const {
        if (x >= 0 && x < width && y >= 0 && y < height && z >= 0 && z < depth && ch >= 0 && ch < channels) {
            int index = ((z * height + y) * width + x) * channels + ch;
            return data[index];
        }
        return 0;
    }
};

#endif // MOCK_VOLUME_H