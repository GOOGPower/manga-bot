#include "Logger.hpp"
#include <iostream>
#include <chrono>
#include <iomanip>

namespace MangaBot {

std::ofstream Logger::logFile_;
std::mutex Logger::logMutex_;
bool Logger::initialized_ = false;

void Logger::initialize() {
    if (!initialized_) {
        logFile_.open("manga_bot.log", std::ios::out | std::ios::app);
        initialized_ = true;
    }
}

std::string Logger::getCurrentTimestamp() {
    auto now = std::chrono::system_clock::now();
    auto time_t = std::chrono::system_clock::to_time_t(now);
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        now.time_since_epoch()) % 1000;

    std::stringstream ss;
    ss << std::put_time(std::localtime(&time_t), "%Y-%m-%d %H:%M:%S");
    ss << '.' << std::setfill('0') << std::setw(3) << ms.count();

    return ss.str();
}

void Logger::info(const std::string& message) {
    std::lock_guard<std::mutex> lock(logMutex_);
    initialize();

    std::string logMessage = "[" + getCurrentTimestamp() + "] INFO: " + message;

    std::cout << logMessage << std::endl;
    if (logFile_.is_open()) {
        logFile_ << logMessage << std::endl;
        logFile_.flush();
    }
}

void Logger::warning(const std::string& message) {
    std::lock_guard<std::mutex> lock(logMutex_);
    initialize();

    std::string logMessage = "[" + getCurrentTimestamp() + "] WARNING: " + message;

    std::cout << logMessage << std::endl;
    if (logFile_.is_open()) {
        logFile_ << logMessage << std::endl;
        logFile_.flush();
    }
}

void Logger::error(const std::string& message) {
    std::lock_guard<std::mutex> lock(logMutex_);
    initialize();

    std::string logMessage = "[" + getCurrentTimestamp() + "] ERROR: " + message;

    std::cerr << logMessage << std::endl;
    if (logFile_.is_open()) {
        logFile_ << logMessage << std::endl;
        logFile_.flush();
    }
}

void Logger::debug(const std::string& message) {
    std::lock_guard<std::mutex> lock(logMutex_);
    initialize();

    std::string logMessage = "[" + getCurrentTimestamp() + "] DEBUG: " + message;

    std::cout << logMessage << std::endl;
    if (logFile_.is_open()) {
        logFile_ << logMessage << std::endl;
        logFile_.flush();
    }
}

void Logger::setLogFile(const std::string& filename) {
    std::lock_guard<std::mutex> lock(logMutex_);

    if (logFile_.is_open()) {
        logFile_.close();
    }

    logFile_.open(filename, std::ios::out | std::ios::app);
    initialized_ = true;
}

} // namespace MangaBot
