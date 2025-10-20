#include "LibraryManager.hpp"
#include "../database/DatabaseManager.hpp"
#include "../utils/Config.hpp"
#include "../utils/Logger.hpp"

namespace MangaBot {

LibraryManager::LibraryManager(DatabaseManager* dbManager, std::shared_ptr<Config> config)
    : dbManager_(dbManager), config_(config) {
    Logger::info("LibraryManager initialized");
}

std::string LibraryManager::getUserLibraryInfo(int64_t userId) {
    Logger::info("Getting library info for user: " + std::to_string(userId));

    std::string info = "📚 Ваша библиотека:\n\n";

    // Get bookmarks
    auto bookmarks = dbManager_->getUserBookmarks(userId);

    if (bookmarks.empty()) {
        info += "Библиотека пуста. Добавьте мангу в закладки!";
    } else {
        info += "Закладки:\n";
        for (const auto& bookmark : bookmarks) {
            // Get manga title
            auto manga = dbManager_->getMangaById(bookmark.manga_id);
            info += "• " + manga.title_ru + " (" + bookmark.bookmark_status + ")\n";
        }
    }

    return info;
}

std::string LibraryManager::getUserReadingHistory(int64_t userId) {
    Logger::info("Getting reading history for user: " + std::to_string(userId));

    auto history = dbManager_->getUserReadingHistory(userId);

    std::string info = "📖 История чтения:\n\n";

    if (history.empty()) {
        info += "История пуста.";
    } else {
        for (const auto& entry : history) {
            auto manga = dbManager_->getMangaById(entry.manga_id);
            auto chapter = dbManager_->getChapterById(entry.last_chapter_id);
            info += "• " + manga.title_ru + " - Глава " + std::to_string(chapter.chapter_number) + "\n";
        }
    }

    return info;
}

std::string LibraryManager::getUserBookmarks(int64_t userId, const std::string& status) {
    Logger::info("Getting bookmarks for user: " + std::to_string(userId) + " with status: " + status);

    auto bookmarks = dbManager_->getUserBookmarks(userId);

    std::string info = "Закладки (" + status + "):\n\n";

    for (const auto& bookmark : bookmarks) {
        if (bookmark.bookmark_status == status) {
            auto manga = dbManager_->getMangaById(bookmark.manga_id);
            info += "• " + manga.title_ru + "\n";
        }
    }

    if (info == "Закладки (" + status + "):\n\n") {
        info += "Нет манги с таким статусом.";
    }

    return info;
}

bool LibraryManager::updateBookmarkStatus(int64_t userId, int mangaId, const std::string& status) {
    Logger::info("Updating bookmark status for user: " + std::to_string(userId) +
                ", manga: " + std::to_string(mangaId) + ", status: " + status);

    // Create UserData struct
    struct UserData {
        int id;
        int64_t user_id;
        int manga_id;
        int last_chapter_id;
        std::string bookmark_status;
        std::string last_viewed_at;
    };

    UserData userData;
    userData.user_id = userId;
    userData.manga_id = mangaId;
    userData.bookmark_status = status;

    return dbManager_->saveUserData(userData);
}

bool LibraryManager::addToReadingHistory(int64_t userId, int mangaId, int chapterId) {
    Logger::info("Adding to reading history for user: " + std::to_string(userId) +
                ", manga: " + std::to_string(mangaId) + ", chapter: " + std::to_string(chapterId));

    // Create UserData struct
    struct UserData {
        int id;
        int64_t user_id;
        int manga_id;
        int last_chapter_id;
        std::string bookmark_status;
        std::string last_viewed_at;
    };

    UserData userData;
    userData.user_id = userId;
    userData.manga_id = mangaId;
    userData.last_chapter_id = chapterId;

    return dbManager_->saveUserData(userData);
}

} // namespace MangaBot
