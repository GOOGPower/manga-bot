#pragma once

#include <string>

namespace MangaBot {

class DatabaseManager;
class Config;

class LibraryManager {
private:
    DatabaseManager* dbManager_;
    std::shared_ptr<Config> config_;

public:
    explicit LibraryManager(DatabaseManager* dbManager, std::shared_ptr<Config> config);

    // Get user's library information
    std::string getUserLibraryInfo(int64_t userId);

    // Get reading history
    std::string getUserReadingHistory(int64_t userId);

    // Get bookmarks by status
    std::string getUserBookmarks(int64_t userId, const std::string& status);

    // Update bookmark status
    bool updateBookmarkStatus(int64_t userId, int mangaId, const std::string& status);

    // Add to reading history
    bool addToReadingHistory(int64_t userId, int mangaId, int chapterId);
};

} // namespace MangaBot
