#include "MessageHandler.hpp"
#include "AuthManager.hpp"
#include "DatabaseManager.hpp"
#include "Config.hpp"
#include "../utils/Logger.hpp"

#include <sstream>

namespace MangaBot {

MessageHandler::MessageHandler(
    TgBot::Bot* bot,
    DatabaseManager* dbManager,
    AuthManager* authManager,
    std::shared_ptr<Config> config
)
    : bot_(bot), dbManager_(dbManager), authManager_(authManager), config_(config) {

    // Initialize additional components
    libraryManager_ = std::make_unique<LibraryManager>(dbManager, config);
    searchEngine_ = std::make_unique<SearchEngine>(dbManager, config);
    mangaParser_ = std::make_unique<MangaAPIParser>(config);

    Logger::info("MessageHandler initialized");
}

void MessageHandler::setupHandlers() {
    // Command handlers
    bot_->getEvents().onCommand("start", [this](TgBot::Message::Ptr message) {
        handleStart(message);
    });

    // Text message handler
    bot_->getEvents().onAnyMessage([this](TgBot::Message::Ptr message) {
        if (message->text.empty()) return;

        std::string command = message->text;
        if (command == "/search" || command.find("🔍") != std::string::npos) {
            handleSearchCommand(message);
        } else if (command == "/library" || command.find("📚") != std::string::npos) {
            handleLibraryCommand(message);
        } else {
            handleTextMessage(message);
        }
    });

    // Contact handler for phone number
    bot_->getEvents().onContact([this](TgBot::Message::Ptr message) {
        handleContact(message);
    });

    // Callback query handler for inline keyboards
    bot_->getEvents().onCallbackQuery([this](TgBot::CallbackQuery::Ptr query) {
        handleCallbackQuery(query);
    });

    Logger::info("Message handlers setup completed");
}

void MessageHandler::handleStart(TgBot::Message::Ptr message) {
    int64_t userId = message->from->id;
    int64_t chatId = message->chat->id;

    Logger::info("Handling /start for user: " + std::to_string(userId));

    if (authManager_->isUserRegistered(userId)) {
        sendMainMenu(chatId);
    } else {
        authManager_->startRegistration(userId);

        std::string response = "Добро пожаловать в бот для чтения манги!\n\n";
        response += "Пожалуйста, введите Вашу Фамилию и Имя.";

        TgBot::ReplyKeyboardMarkup::Ptr keyboard = TgBot::ReplyKeyboardMarkup::Ptr(new TgBot::ReplyKeyboardMarkup);
        keyboard->resizeKeyboard = true;

        bot_->getApi().sendMessage(chatId, response, false, 0, keyboard);
        setUserState(userId, "WAITING_FOR_NAME");
    }
}

void MessageHandler::handleTextMessage(TgBot::Message::Ptr message) {
    int64_t userId = message->from->id;
    int64_t chatId = message->chat->id;

    std::string state = getUserState(userId);

    if (state == "WAITING_FOR_NAME") {
        handleRegistrationStep(message);
    } else if (state == "WAITING_FOR_PHONE") {
        handleRegistrationStep(message);
    } else {
        // Handle search queries or other text input
        std::string response = "Используйте команды:\n";
        response += "/search - поиск манги\n";
        response += "/library - ваша библиотека";

        bot_->getApi().sendMessage(chatId, response);
    }
}

void MessageHandler::handleContact(TgBot::Message::Ptr message) {
    int64_t userId = message->from->id;
    int64_t chatId = message->chat->id;

    if (message->contact && message->contact->phoneNumber.length() > 0) {
        std::string phoneNumber = message->contact->phoneNumber;

        if (authManager_->processPhoneNumber(userId, phoneNumber)) {
            sendMainMenu(chatId);

            std::string successMsg = "Регистрация завершена успешно! Добро пожаловать!";
            bot_->getApi().sendMessage(chatId, successMsg);

            setUserState(userId, "REGISTERED");
        } else {
            std::string errorMsg = "Ошибка при обработке номера телефона. Попробуйте еще раз.";
            bot_->getApi().sendMessage(chatId, errorMsg);
        }
    }
}

void MessageHandler::handleCallbackQuery(TgBot::CallbackQuery::Ptr query) {
    int64_t userId = query->from->id;
    std::string data = query->data;

    Logger::info("Handling callback query: " + data + " for user: " + std::to_string(userId));

    // Handle different callback actions (bookmark, read, etc.)
    // Implementation depends on specific actions
}

void MessageHandler::handleSearchCommand(TgBot::Message::Ptr message) {
    int64_t chatId = message->chat->id;

    if (!authManager_->isUserRegistered(message->from->id)) {
        handleStart(message);
        return;
    }

    std::string response = "🔍 Поиск манги\n\n";
    response += "Введите название манги для поиска:";

    TgBot::ForceReply::Ptr forceReply = TgBot::ForceReply::Ptr(new TgBot::ForceReply);
    bot_->getApi().sendMessage(chatId, response, false, 0, forceReply);

    setUserState(message->from->id, "WAITING_FOR_SEARCH");
}

void MessageHandler::handleLibraryCommand(TgBot::Message::Ptr message) {
    int64_t userId = message->from->id;
    int64_t chatId = message->chat->id;

    if (!authManager_->isUserRegistered(userId)) {
        handleStart(message);
        return;
    }

    // Get user library data and send
    std::string libraryInfo = libraryManager_->getUserLibraryInfo(userId);

    TgBot::InlineKeyboardMarkup::Ptr keyboard = TgBot::InlineKeyboardMarkup::Ptr(new TgBot::InlineKeyboardMarkup);

    // Add inline keyboard buttons for different bookmark statuses
    std::vector<TgBot::InlineKeyboardButton::Ptr> buttons;

    TgBot::InlineKeyboardButton::Ptr readingBtn = TgBot::InlineKeyboardButton::Ptr(new TgBot::InlineKeyboardButton);
    readingBtn->text = "ЧИТАЮ";
    readingBtn->callbackData = "bookmark_reading";
    buttons.push_back(readingBtn);

    TgBot::InlineKeyboardButton::Ptr plannedBtn = TgBot::InlineKeyboardButton::Ptr(new TgBot::InlineKeyboardButton);
    plannedBtn->text = "В ПЛАНАХ";
    plannedBtn->callbackData = "bookmark_planned";
    buttons.push_back(plannedBtn);

    keyboard->inlineKeyboard.push_back(buttons);

    bot_->getApi().sendMessage(chatId, libraryInfo, false, 0, keyboard);
}

void MessageHandler::sendMainMenu(int64_t chatId) {
    TgBot::ReplyKeyboardMarkup::Ptr keyboard = TgBot::ReplyKeyboardMarkup::Ptr(new TgBot::ReplyKeyboardMarkup);
    keyboard->resizeKeyboard = true;

    std::vector<TgBot::KeyboardButton::Ptr> row1;
    TgBot::KeyboardButton::Ptr searchBtn = TgBot::KeyboardButton::Ptr(new TgBot::KeyboardButton);
    searchBtn->text = "🔍 Поиск";
    row1.push_back(searchBtn);

    TgBot::KeyboardButton::Ptr libraryBtn = TgBot::KeyboardButton::Ptr(new TgBot::KeyboardButton);
    libraryBtn->text = "📚 Библиотека";
    row1.push_back(libraryBtn);

    keyboard->keyboard.push_back(row1);

    bot_->getApi().sendMessage(chatId, "Главное меню:", false, 0, keyboard);
}

void MessageHandler::sendErrorMessage(int64_t chatId, const std::string& error) {
    bot_->getApi().sendMessage(chatId, "❌ Ошибка: " + error);
}

std::string MessageHandler::getUserState(int64_t userId) {
    auto it = userStates_.find(userId);
    return (it != userStates_.end()) ? it->second : "UNKNOWN";
}

void MessageHandler::setUserState(int64_t userId, const std::string& state) {
    userStates_[userId] = state;
}

void MessageHandler::handleRegistrationStep(TgBot::Message::Ptr message) {
    int64_t userId = message->from->id;
    int64_t chatId = message->chat->id;

    std::string state = getUserState(userId);

    if (state == "WAITING_FOR_NAME") {
        std::string fullName = message->text;

        if (authManager_->processFullName(userId, fullName)) {
            std::string response = "Спасибо! Теперь отправьте свой номер телефона.";

            TgBot::ReplyKeyboardMarkup::Ptr keyboard = TgBot::ReplyKeyboardMarkup::Ptr(new TgBot::ReplyKeyboardMarkup);
            keyboard->resizeKeyboard = true;

            std::vector<TgBot::KeyboardButton::Ptr> row;
            TgBot::KeyboardButton::Ptr contactBtn = TgBot::KeyboardButton::Ptr(new TgBot::KeyboardButton);
            contactBtn->text = "📱 Отправить номер телефона";
            contactBtn->requestContact = true;
            row.push_back(contactBtn);

            keyboard->keyboard.push_back(row);

            bot_->getApi().sendMessage(chatId, response, false, 0, keyboard);
            setUserState(userId, "WAITING_FOR_PHONE");
        } else {
            std::string errorMsg = "Ошибка при обработке имени. Попробуйте еще раз.";
            bot_->getApi().sendMessage(chatId, errorMsg);
        }
    }
}

} // namespace MangaBot
