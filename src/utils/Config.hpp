#pragma once

#include <string>
#include <unordered_map>
#include <memory>

namespace MangaBot {

class Config {
private:
    std::unordered_map<std::string, std::string> settings_;

    void loadFromFile(const std::string& filename);
    void loadDefaults();

public:
    Config();

    // Bot settings
    std::string getBotToken() const { return getString("bot.token"); }
    std::string getWebhookUrl() const { return getString("bot.webhook_url"); }
    int getMaxConnections() const { return getInt("bot.max_connections", 40); }

    // Database settings
    std::string getDatabasePath() const { return getString("database.path", "data/manga_bot.db"); }
    int getConnectionPoolSize() const { return getInt("database.connection_pool_size", 10); }

    // Image processing settings
    int getMaxImageWidth() const { return getInt("image_processing.max_image_width", 1200); }
    int getCompressionQuality() const { return getInt("image_processing.compression_quality", 85); }
    int getMaxChapterSizeMB() const { return getInt("image_processing.max_chapter_size_mb", 50); }

    // Performance settings
    int getThreadPoolSize() const { return getInt("performance.thread_pool_size", 8); }
    int getSessionTimeoutMinutes() const { return getInt("performance.session_timeout_minutes", 30); }

    // Generic getters
    std::string getString(const std::string& key, const std::string& defaultValue = "") const;
    int getInt(const std::string& key, int defaultValue = 0) const;
    bool getBool(const std::string& key, bool defaultValue = false) const;

    // Setters for runtime configuration
    void setString(const std::string& key, const std::string& value);
    void setInt(const std::string& key, int value);
    void setBool(const std::string& key, bool value);

    // Save configuration to file
    void saveToFile(const std::string& filename);
};

} // namespace MangaBot
