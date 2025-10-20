#include "DatabaseManager.hpp"
#include "../utils/Config.hpp"
#include "../utils/Logger.hpp"
#include "../auth/AuthManager.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>

namespace MangaBot {

// Simple structs for database operations
struct MangaTitle {
    int id;
    std::string title_ru;
    std::string title_en;
    std::string description_ru;
    std::string description_en;
    std::string author;
    std::string publication_status;
    std::string cover_url;
};

struct MangaChapter {
    int id;
    int manga_id;
    double chapter_number;
    std::string title;
    std::string release_date;
};

struct Category {
    int id;
    std::string name_ru;
    std::string name_en;
};

struct UserData {
    int id;
    int64_t user_id;
    int manga_id;
    int last_chapter_id;
    std::string bookmark_status;
    std::string last_viewed_at;
};

DatabaseManager::DatabaseManager(std::shared_ptr<Config> config)
    : config_(config), db_(nullptr) {

    std::string dbPath = getDatabasePath();

    Logger::info("Connecting to database: " + dbPath);

    if (sqlite3_open(dbPath.c_str(), &db_) != SQLITE_OK) {
        std::string error = "Failed to open database: " + std::string(sqlite3_errmsg(db_));
        Logger::error(error);
        throw std::runtime_error(error);
    }

    initializeDatabase();
    Logger::info("Database initialized successfully");
}

DatabaseManager::~DatabaseManager() {
    if (db_) {
        sqlite3_close(db_);
        Logger::info("Database connection closed");
    }
}

std::string DatabaseManager::getDatabasePath() {
    return config_->getDatabasePath();
}

void DatabaseManager::initializeDatabase() {
    // Enable foreign keys
    executeSQL("PRAGMA foreign_keys = ON;");

    // Run migrations
    runMigrations();
}

void DatabaseManager::runMigrations() {
    Logger::info("Running database migrations...");

    createTables();
    insertInitialData();

    Logger::info("Database migrations completed");
}

void DatabaseManager::createTables() {
    // Users table
    executeSQL(
        "CREATE TABLE IF NOT EXISTS users ("
        "id INTEGER PRIMARY KEY,"
        "first_name TEXT NOT NULL,"
        "last_name TEXT NOT NULL,"
        "phone_number TEXT,"
        "registered_at TEXT NOT NULL"
        ")"
    );

    // Manga titles table
    executeSQL(
        "CREATE TABLE IF NOT EXISTS manga_titles ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "title_ru TEXT NOT NULL,"
        "title_en TEXT,"
        "description_ru TEXT,"
        "description_en TEXT,"
        "author TEXT,"
        "publication_status TEXT CHECK(publication_status IN ('ONGOING', 'COMPLETED', 'PAUSED')),"
        "cover_url TEXT"
        ")"
    );

    // Manga chapters table
    executeSQL(
        "CREATE TABLE IF NOT EXISTS manga_chapters ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "manga_id INTEGER NOT NULL,"
        "chapter_number REAL NOT NULL,"
        "title TEXT,"
        "release_date TEXT,"
        "FOREIGN KEY (manga_id) REFERENCES manga_titles(id)"
        ")"
    );

    // Categories table
    executeSQL(
        "CREATE TABLE IF NOT EXISTS categories ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "name_ru TEXT UNIQUE NOT NULL,"
        "name_en TEXT UNIQUE"
        ")"
    );

    // Manga-Category relationship table
    executeSQL(
        "CREATE TABLE IF NOT EXISTS manga_category ("
        "manga_id INTEGER NOT NULL,"
        "category_id INTEGER NOT NULL,"
        "PRIMARY KEY (manga_id, category_id),"
        "FOREIGN KEY (manga_id) REFERENCES manga_titles(id),"
        "FOREIGN KEY (category_id) REFERENCES categories(id)"
        ")"
    );

    // User data (bookmarks and history)
    executeSQL(
        "CREATE TABLE IF NOT EXISTS user_data ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "user_id INTEGER NOT NULL,"
        "manga_id INTEGER NOT NULL,"
        "last_chapter_id INTEGER,"
        "bookmark_status TEXT CHECK(bookmark_status IN ('ЧИТАЮ', 'В ПЛАНАХ', 'ПРОЧИТАНО', 'НЕ ИНТЕРЕСНО')),"
        "last_viewed_at TEXT,"
        "FOREIGN KEY (user_id) REFERENCES users(id),"
        "FOREIGN KEY (manga_id) REFERENCES manga_titles(id),"
        "FOREIGN KEY (last_chapter_id) REFERENCES manga_chapters(id),"
        "UNIQUE(user_id, manga_id)"
        ")"
    );

    Logger::info("Database tables created");
}

void DatabaseManager::insertInitialData() {
    // Insert some sample categories
    executeSQL("INSERT OR IGNORE INTO categories (name_ru, name_en) VALUES "
               "('Фэнтези', 'Fantasy'),"
               "('Научная фантастика', 'Science Fiction'),"
               "('Романтика', 'Romance'),"
               "('Приключения', 'Adventure'),"
               "('Боевик', 'Action')");

    // Insert sample manga (for testing)
    executeSQL("INSERT OR IGNORE INTO manga_titles (title_ru, title_en, description_ru, author, publication_status) VALUES "
               "('Атака титанов', 'Attack on Titan', 'История о выживании человечества против гигантских существ', 'Хадзимэ Исаяма', 'COMPLETED')");

    Logger::info("Initial data inserted");
}

int DatabaseManager::executeSQL(const std::string& sql) {
    char* errorMessage = nullptr;

    if (sqlite3_exec(db_, sql.c_str(), nullptr, nullptr, &errorMessage) != SQLITE_OK) {
        std::string error = "SQL error: " + std::string(errorMessage);
        sqlite3_free(errorMessage);
        Logger::error(error);
        throw std::runtime_error(error);
    }

    return sqlite3_changes(db_);
}

// User operations
bool DatabaseManager::userExists(int64_t userId) {
    std::string sql = "SELECT COUNT(*) FROM users WHERE id = " + std::to_string(userId);

    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db_, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        Logger::error("Failed to prepare statement for userExists");
        return false;
    }

    bool exists = false;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        exists = sqlite3_column_int(stmt, 0) > 0;
    }

    sqlite3_finalize(stmt);
    return exists;
}

bool DatabaseManager::saveUser(const User& user) {
    std::string sql = "INSERT OR REPLACE INTO users (id, first_name, last_name, phone_number, registered_at) "
                     "VALUES (?, ?, ?, ?, ?)";

    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db_, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        Logger::error("Failed to prepare statement for saveUser");
        return false;
    }

    sqlite3_bind_int64(stmt, 1, user.id);
    sqlite3_bind_text(stmt, 2, user.firstName.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 3, user.lastName.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 4, user.phoneNumber.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 5, user.registeredAt.c_str(), -1, SQLITE_STATIC);

    bool success = (sqlite3_step(stmt) == SQLITE_DONE);
    sqlite3_finalize(stmt);

    if (!success) {
        Logger::error("Failed to save user to database");
    }

    return success;
}

User DatabaseManager::getUser(int64_t userId) {
    std::string sql = "SELECT first_name, last_name, phone_number, registered_at FROM users WHERE id = " + std::to_string(userId);

    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db_, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        Logger::error("Failed to prepare statement for getUser");
        User emptyUser;
        emptyUser.id = userId;
        return emptyUser;
    }

    User user;
    user.id = userId;

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        user.firstName = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
        user.lastName = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        user.phoneNumber = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
        user.registeredAt = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
    }

    sqlite3_finalize(stmt);
    return user;
}

// Placeholder implementations for other methods
std::vector<MangaTitle> DatabaseManager::searchMangaByTitle(const std::string& query) {
    std::vector<MangaTitle> results;
    // Implementation would go here
    return results;
}

std::vector<MangaTitle> DatabaseManager::getMangaByCategory(int categoryId) {
    std::vector<MangaTitle> results;
    return results;
}

MangaTitle DatabaseManager::getMangaById(int mangaId) {
    MangaTitle title;
    title.id = mangaId;
    return title;
}

std::vector<MangaChapter> DatabaseManager::getChaptersForManga(int mangaId) {
    std::vector<MangaChapter> chapters;
    return chapters;
}

MangaChapter DatabaseManager::getChapterById(int chapterId) {
    MangaChapter chapter;
    chapter.id = chapterId;
    return chapter;
}

std::vector<Category> DatabaseManager::getAllCategories() {
    std::vector<Category> categories;
    return categories;
}

std::vector<UserData> DatabaseManager::getUserBookmarks(int64_t userId) {
    std::vector<UserData> bookmarks;
    return bookmarks;
}

std::vector<UserData> DatabaseManager::getUserReadingHistory(int64_t userId) {
    std::vector<UserData> history;
    return history;
}

bool DatabaseManager::saveUserData(const UserData& userData) {
    return true;
}

void DatabaseManager::beginTransaction() {
    executeSQL("BEGIN TRANSACTION");
}

void DatabaseManager::commitTransaction() {
    executeSQL("COMMIT");
}

void DatabaseManager::rollbackTransaction() {
    executeSQL("ROLLBACK");
}

} // namespace MangaBot
