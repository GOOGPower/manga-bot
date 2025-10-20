#include "ImageProcessor.hpp"
#include "../utils/Config.hpp"
#include "../utils/Logger.hpp"

#include <opencv2/opencv.hpp>

namespace MangaBot {

ImageProcessor::ImageProcessor(std::shared_ptr<Config> config)
    : config_(config) {
    Logger::info("ImageProcessor initialized");
}

std::vector<uint8_t> ImageProcessor::mergeImagesVertically(const std::vector<std::vector<uint8_t>>& images) {
    Logger::info("Merging " + std::to_string(images.size()) + " images vertically");

    if (images.empty()) {
        return {};
    }

    std::vector<cv::Mat> mats;
    int maxWidth = 0;
    int totalHeight = 0;

    // Load all images
    for (const auto& imageData : images) {
        cv::Mat img = cv::imdecode(imageData, cv::IMREAD_COLOR);
        if (img.empty()) {
            Logger::warning("Failed to decode image");
            continue;
        }

        mats.push_back(img);
        maxWidth = std::max(maxWidth, img.cols);
        totalHeight += img.rows;
    }

    if (mats.empty()) {
        Logger::error("No valid images to merge");
        return {};
    }

    // Resize images to same width if necessary
    int targetWidth = config_->getMaxImageWidth();
    if (maxWidth > targetWidth) {
        double scale = static_cast<double>(targetWidth) / maxWidth;
        totalHeight = static_cast<int>(totalHeight * scale);

        for (auto& mat : mats) {
            int newWidth = static_cast<int>(mat.cols * scale);
            int newHeight = static_cast<int>(mat.rows * scale);
            cv::resize(mat, mat, cv::Size(newWidth, newHeight));
        }
        maxWidth = targetWidth;
    }

    // Create result image
    cv::Mat result = cv::Mat::zeros(totalHeight, maxWidth, CV_8UC3);

    int currentY = 0;
    for (const auto& mat : mats) {
        cv::Rect roi(0, currentY, mat.cols, mat.rows);
        mat.copyTo(result(roi));
        currentY += mat.rows;
    }

    // Compress the result
    return compressImage(std::vector<uint8_t>(result.data, result.data + result.total() * result.elemSize()));
}

std::vector<uint8_t> ImageProcessor::compressImage(const std::vector<uint8_t>& image, int quality) {
    Logger::info("Compressing image with quality: " + std::to_string(quality));

    cv::Mat img = cv::imdecode(image, cv::IMREAD_COLOR);
    if (img.empty()) {
        Logger::error("Failed to decode image for compression");
        return image;
    }

    std::vector<int> params;
    params.push_back(cv::IMWRITE_JPEG_QUALITY);
    params.push_back(quality);

    std::vector<uint8_t> compressedData;
    if (cv::imencode(".jpg", img, compressedData, params)) {
        Logger::info("Image compressed from " + std::to_string(image.size()) +
                    " to " + std::to_string(compressedData.size()) + " bytes");
        return compressedData;
    } else {
        Logger::error("Failed to compress image");
        return image;
    }
}

bool ImageProcessor::loadImageFromMemory(const std::vector<uint8_t>& data) {
    cv::Mat img = cv::imdecode(data, cv::IMREAD_COLOR);
    return !img.empty();
}

std::pair<int, int> ImageProcessor::getImageDimensions(const std::vector<uint8_t>& data) {
    cv::Mat img = cv::imdecode(data, cv::IMREAD_COLOR);
    if (img.empty()) {
        return {0, 0};
    }
    return {img.cols, img.rows};
}

} // namespace MangaBot
