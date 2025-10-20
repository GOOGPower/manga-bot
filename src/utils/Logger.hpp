#pragma once

#include <string>
#include <fstream>
#include <mutex>

namespace MangaBot {

class Logger {
private:
    static std::ofstream logFile_;
    static std::mutex logMutex_;
    static bool initialized_;

    static void initialize();
    static std::string getCurrentTimestamp();

public:
    static void info(const std::string& message);
    static void warning(const std::string& message);
    static void error(const std::string& message);
    static void debug(const std::string& message);

    static void setLogFile(const std::string& filename);
};

} // namespace MangaBot
