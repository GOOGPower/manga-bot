#pragma once

#include <vector>
#include <string>
#include <future>

namespace MangaBot {

class Config;

class MangaAPIParser {
private:
    std::shared_ptr<Config> config_;

public:
    explicit MangaAPIParser(std::shared_ptr<Config> config);

    // Get chapter page URLs
    std::vector<std::string> getChapterPages(int chapterId);

    // Download image asynchronously
    std::future<std::vector<uint8_t>> downloadImage(const std::string& url);

    // Get manga information
    struct MangaInfo {
        int id;
        std::string title_ru;
        std::string title_en;
        std::string description_ru;
        std::string description_en;
        std::string author;
        std::string publication_status;
        std::string cover_url;
    };

    MangaInfo getMangaInfo(int mangaId);
};

} // namespace MangaBot
