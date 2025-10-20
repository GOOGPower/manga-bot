#include "src/bot/TelegramBot.hpp"
#include "src/utils/Logger.hpp"

#include <iostream>
#include <string>
#include <csignal>
#include <memory>

namespace MangaBot {

std::unique_ptr<TelegramBot> bot;
bool running = true;

void signalHandler(int signal) {
    Logger::info("Received signal: " + std::to_string(signal));
    running = false;

    if (bot) {
        bot->stop();
    }
}

} // namespace MangaBot

int main() {
    try {
        Logger::info("Starting Manga Bot...");

        // Register signal handlers
        std::signal(SIGINT, MangaBot::signalHandler);
        std::signal(SIGTERM, MangaBot::signalHandler);

        // Get bot token from config or command line
        std::string token;

        // Try to read from config file first
        std::ifstream configFile("config/bot_config.ini");
        if (configFile.is_open()) {
            std::string line;
            while (std::getline(configFile, line)) {
                if (line.find("token = ") == 0) {
                    token = line.substr(8); // Remove "token = "
                    break;
                }
            }
            configFile.close();
        }

        // If not found in config, ask user
        if (token.empty()) {
            std::cout << "Enter your Telegram Bot Token: ";
            std::getline(std::cin, token);

            if (token.empty()) {
                Logger::error("Bot token is required!");
                return 1;
            }
        }

        // Create and start bot
        MangaBot::bot = std::make_unique<MangaBot::TelegramBot>(token);
        MangaBot::bot->start();

        // Keep main thread alive
        while (MangaBot::running) {
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }

        Logger::info("Manga Bot stopped successfully");
        return 0;

    } catch (const std::exception& e) {
        Logger::error("Fatal error: " + std::string(e.what()));
        return 1;
    } catch (...) {
        Logger::error("Unknown fatal error");
        return 1;
    }
}
