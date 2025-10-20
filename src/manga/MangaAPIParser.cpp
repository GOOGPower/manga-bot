#include "MangaAPIParser.hpp"
#include "../utils/Config.hpp"
#include "../utils/Logger.hpp"

#include <chrono>
#include <thread>

namespace MangaBot {

MangaAPIParser::MangaAPIParser(std::shared_ptr<Config> config)
    : config_(config) {
    Logger::info("MangaAPIParser initialized (stub implementation)");
}

std::vector<std::string> MangaAPIParser::getChapterPages(int chapterId) {
    Logger::info("Getting chapter pages for chapter ID: " + std::to_string(chapterId));

    // Stub implementation - return sample URLs
    std::vector<std::string> pages;

    // Simulate API call delay
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    // For demonstration, return 5 sample image URLs
    for (int i = 1; i <= 5; ++i) {
        pages.push_back("https://example.com/manga/chapter" + std::to_string(chapterId) + "/page" + std::to_string(i) + ".jpg");
    }

    Logger::info("Retrieved " + std::to_string(pages.size()) + " pages for chapter: " + std::to_string(chapterId));
    return pages;
}

std::future<std::vector<uint8_t>> MangaAPIParser::downloadImage(const std::string& url) {
    Logger::info("Downloading image from: " + url);

    return std::async(std::launch::async, [url]() {
        // Stub implementation - simulate image download
        std::this_thread::sleep_for(std::chrono::milliseconds(200));

        // Return sample image data (1x1 pixel PNG)
        std::vector<uint8_t> imageData = {
            0x89, 0x50, 0x4E, 0x47, 0x0D, 0x0A, 0x1A, 0x0A, // PNG signature
            // ... (simplified PNG data)
        };

        Logger::info("Downloaded image from: " + url + " (" + std::to_string(imageData.size()) + " bytes)");
        return imageData;
    });
}

MangaAPIParser::MangaInfo MangaAPIParser::getMangaInfo(int mangaId) {
    Logger::info("Getting manga info for ID: " + std::to_string(mangaId));

    // Stub implementation
    MangaInfo info;
    info.id = mangaId;
    info.title_ru = "Тестовая манга";
    info.title_en = "Test Manga";
    info.description_ru = "Описание тестовой манги";
    info.author = "Тестовый автор";
    info.publication_status = "ONGOING";
    info.cover_url = "https://example.com/cover.jpg";

    return info;
}

} // namespace MangaBot
