#pragma once

#include <vector>
#include <string>
#include <memory>

namespace MangaBot {

class Config;

class ImageProcessor {
private:
    std::shared_ptr<Config> config_;

public:
    explicit ImageProcessor(std::shared_ptr<Config> config);

    // Merge multiple images vertically
    std::vector<uint8_t> mergeImagesVertically(const std::vector<std::vector<uint8_t>>& images);

    // Compress image
    std::vector<uint8_t> compressImage(const std::vector<uint8_t>& image, int quality = 85);

    // Load image from memory
    bool loadImageFromMemory(const std::vector<uint8_t>& data);

    // Get image dimensions
    std::pair<int, int> getImageDimensions(const std::vector<uint8_t>& data);
};

} // namespace MangaBot
