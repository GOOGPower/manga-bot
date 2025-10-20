#include "TelegramBot.hpp"
#include "MessageHandler.hpp"
#include "DatabaseManager.hpp"
#include "AuthManager.hpp"
#include "Config.hpp"
#include "../utils/Logger.hpp"

#include <thread>
#include <chrono>

namespace MangaBot {

TelegramBot::TelegramBot(const std::string& token)
    : token_(token), running_(false) {
    Logger::info("Initializing TelegramBot with token: " + token);

    bot_ = std::make_unique<TgBot::Bot>(token);

    // Initialize configuration
    config_ = std::make_shared<Config>();

    // Initialize database manager
    dbManager_ = std::make_unique<DatabaseManager>(config_);

    // Initialize authentication manager
    authManager_ = std::make_unique<AuthManager>(dbManager_.get());

    // Initialize message handler
    messageHandler_ = std::make_unique<MessageHandler>(
        bot_.get(),
        dbManager_.get(),
        authManager_.get(),
        config_.get()
    );

    Logger::info("TelegramBot initialized successfully");
}

TelegramBot::~TelegramBot() {
    stop();
}

void TelegramBot::start() {
    if (running_) {
        Logger::warning("Bot is already running");
        return;
    }

    Logger::info("Starting TelegramBot...");
    running_ = true;

    try {
        setupHandlers();

        Logger::info("Bot started successfully. Press Ctrl+C to stop.");

        // Start long polling in a separate thread
        std::thread pollingThread([this]() {
            try {
                bot_->getApi().deleteWebhook();
                TgBot::TgLongPoll longPoll(*bot_);
                while (running_) {
                    longPoll.start();
                }
            } catch (const std::exception& e) {
                Logger::error("Error in polling thread: " + std::string(e.what()));
                running_ = false;
            }
        });

        pollingThread.detach();

    } catch (const std::exception& e) {
        Logger::error("Failed to start bot: " + std::string(e.what()));
        running_ = false;
        throw;
    }
}

void TelegramBot::stop() {
    if (!running_) {
        return;
    }

    Logger::info("Stopping TelegramBot...");
    running_ = false;

    if (bot_) {
        bot_->getApi().sendMessage(
            TgBot::User().id, // This should be properly handled
            "Bot is stopping..."
        );
    }

    Logger::info("TelegramBot stopped");
}

void TelegramBot::setupHandlers() {
    messageHandler_->setupHandlers();
    Logger::info("Message handlers setup completed");
}

} // namespace MangaBot
