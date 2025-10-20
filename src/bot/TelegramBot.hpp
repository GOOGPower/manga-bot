#pragma once

#include <memory>
#include <string>
#include <tgbot/tgbot.h>

namespace MangaBot {

class MessageHandler;
class DatabaseManager;
class AuthManager;
class Config;

class TelegramBot {
private:
    std::string token_;
    std::unique_ptr<TgBot::Bot> bot_;
    std::unique_ptr<MessageHandler> messageHandler_;
    std::unique_ptr<DatabaseManager> dbManager_;
    std::unique_ptr<AuthManager> authManager_;
    std::shared_ptr<Config> config_;

    bool running_;

public:
    explicit TelegramBot(const std::string& token);
    ~TelegramBot();

    void start();
    void stop();
    void setupHandlers();

    TgBot::Bot& getBot() { return *bot_; }
    bool isRunning() const { return running_; }
};

} // namespace MangaBot
