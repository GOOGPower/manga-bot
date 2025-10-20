#pragma once

#include <memory>
#include <string>
#include <tgbot/tgbot.h>

namespace MangaBot {

class DatabaseManager;
class AuthManager;
class Config;
class LibraryManager;
class SearchEngine;
class MangaAPIParser;

class MessageHandler {
private:
    TgBot::Bot* bot_;
    DatabaseManager* dbManager_;
    AuthManager* authManager_;
    std::shared_ptr<Config> config_;

    std::unique_ptr<LibraryManager> libraryManager_;
    std::unique_ptr<SearchEngine> searchEngine_;
    std::unique_ptr<MangaAPIParser> mangaParser_;

    // User session management
    std::unordered_map<int64_t, std::string> userStates_;

public:
    MessageHandler(
        TgBot::Bot* bot,
        DatabaseManager* dbManager,
        AuthManager* authManager,
        std::shared_ptr<Config> config
    );

    void setupHandlers();

private:
    // Message handlers
    void handleStart(TgBot::Message::Ptr message);
    void handleTextMessage(TgBot::Message::Ptr message);
    void handleContact(TgBot::Message::Ptr message);
    void handleCallbackQuery(TgBot::CallbackQuery::Ptr query);

    // Command handlers
    void handleSearchCommand(TgBot::Message::Ptr message);
    void handleLibraryCommand(TgBot::Message::Ptr message);

    // Utility methods
    void sendMainMenu(int64_t chatId);
    void sendErrorMessage(int64_t chatId, const std::string& error);
    std::string getUserState(int64_t userId);
    void setUserState(int64_t userId, const std::string& state);

    // Registration flow
    void handleRegistrationStep(TgBot::Message::Ptr message);
};

} // namespace MangaBot
