#pragma once

#include <memory>
#include <string>
#include <vector>
#include <sqlite3.h>

namespace MangaBot {

class Config;
struct User;

// Forward declarations
struct MangaTitle;
struct MangaChapter;
struct Category;
struct UserData;

class DatabaseManager {
private:
    std::shared_ptr<Config> config_;
    sqlite3* db_;

    void initializeDatabase();
    void runMigrations();
    void createTables();
    void insertInitialData();

    // Helper methods
    int executeSQL(const std::string& sql);
    std::string getDatabasePath();

public:
    explicit DatabaseManager(std::shared_ptr<Config> config);
    ~DatabaseManager();

    // User operations
    bool userExists(int64_t userId);
    bool saveUser(const User& user);
    User getUser(int64_t userId);

    // Manga operations
    std::vector<MangaTitle> searchMangaByTitle(const std::string& query);
    std::vector<MangaTitle> getMangaByCategory(int categoryId);
    MangaTitle getMangaById(int mangaId);

    // Chapter operations
    std::vector<MangaChapter> getChaptersForManga(int mangaId);
    MangaChapter getChapterById(int chapterId);

    // Category operations
    std::vector<Category> getAllCategories();

    // User data operations (bookmarks, history)
    std::vector<UserData> getUserBookmarks(int64_t userId);
    std::vector<UserData> getUserReadingHistory(int64_t userId);
    bool saveUserData(const UserData& userData);

    // Utility methods
    void beginTransaction();
    void commitTransaction();
    void rollbackTransaction();

    sqlite3* getDatabase() { return db_; }
};

} // namespace MangaBot
