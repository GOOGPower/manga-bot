#include "Config.hpp"
#include "../utils/Logger.hpp"

#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>

namespace MangaBot {

Config::Config() {
    loadDefaults();
    loadFromFile("config/bot_config.ini");
}

void Config::loadDefaults() {
    // Bot defaults
    settings_["bot.token"] = "";
    settings_["bot.webhook_url"] = "";
    settings_["bot.max_connections"] = "40";

    // Database defaults
    settings_["database.path"] = "data/manga_bot.db";
    settings_["database.connection_pool_size"] = "10";

    // Image processing defaults
    settings_["image_processing.max_image_width"] = "1200";
    settings_["image_processing.compression_quality"] = "85";
    settings_["image_processing.max_chapter_size_mb"] = "50";

    // Performance defaults
    settings_["performance.thread_pool_size"] = "8";
    settings_["performance.session_timeout_minutes"] = "30";

    Logger::info("Default configuration loaded");
}

void Config::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        Logger::warning("Configuration file not found: " + filename);
        return;
    }

    std::string line;
    int lineNumber = 0;

    while (std::getline(file, line)) {
        lineNumber++;

        // Skip empty lines and comments
        if (line.empty() || line[0] == '#' || line[0] == ';') {
            continue;
        }

        // Parse key=value pairs
        size_t pos = line.find('=');
        if (pos != std::string::npos) {
            std::string key = line.substr(0, pos);
            std::string value = line.substr(pos + 1);

            // Trim whitespace
            key.erase(key.begin(), std::find_if(key.begin(), key.end(), [](unsigned char ch) {
                return !std::isspace(ch);
            }));
            key.erase(std::find_if(key.rbegin(), key.rend(), [](unsigned char ch) {
                return !std::isspace(ch);
            }).base(), key.end());

            value.erase(value.begin(), std::find_if(value.begin(), value.end(), [](unsigned char ch) {
                return !std::isspace(ch);
            }));
            value.erase(std::find_if(value.rbegin(), value.rend(), [](unsigned char ch) {
                return !std::isspace(ch);
            }).base(), value.end());

            if (!key.empty()) {
                settings_[key] = value;
            }
        }
    }

    file.close();
    Logger::info("Configuration loaded from: " + filename);
}

std::string Config::getString(const std::string& key, const std::string& defaultValue) const {
    auto it = settings_.find(key);
    return (it != settings_.end()) ? it->second : defaultValue;
}

int Config::getInt(const std::string& key, int defaultValue) const {
    std::string value = getString(key);
    if (value.empty()) {
        return defaultValue;
    }

    try {
        return std::stoi(value);
    } catch (const std::exception&) {
        Logger::warning("Invalid integer value for key '" + key + "': " + value);
        return defaultValue;
    }
}

bool Config::getBool(const std::string& key, bool defaultValue) const {
    std::string value = getString(key);
    if (value.empty()) {
        return defaultValue;
    }

    std::string lowerValue = value;
    std::transform(lowerValue.begin(), lowerValue.end(), lowerValue.begin(), ::tolower);

    if (lowerValue == "true" || lowerValue == "1" || lowerValue == "yes" || lowerValue == "on") {
        return true;
    } else if (lowerValue == "false" || lowerValue == "0" || lowerValue == "no" || lowerValue == "off") {
        return false;
    }

    Logger::warning("Invalid boolean value for key '" + key + "': " + value);
    return defaultValue;
}

void Config::setString(const std::string& key, const std::string& value) {
    settings_[key] = value;
}

void Config::setInt(const std::string& key, int value) {
    settings_[key] = std::to_string(value);
}

void Config::setBool(const std::string& key, bool value) {
    settings_[key] = value ? "true" : "false";
}

void Config::saveToFile(const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        Logger::error("Failed to open configuration file for writing: " + filename);
        return;
    }

    for (const auto& pair : settings_) {
        file << pair.first << "=" << pair.second << std::endl;
    }

    file.close();
    Logger::info("Configuration saved to: " + filename);
}

} // namespace MangaBot
