#include "AuthManager.hpp"
#include "../database/DatabaseManager.hpp"
#include "../utils/Logger.hpp"

#include <sstream>
#include <ctime>
#include <iomanip>

namespace MangaBot {

AuthManager::AuthManager(DatabaseManager* dbManager)
    : dbManager_(dbManager) {
    Logger::info("AuthManager initialized");
}

bool AuthManager::isUserRegistered(int64_t userId) {
    try {
        // Check if user exists in database
        return dbManager_->userExists(userId);
    } catch (const std::exception& e) {
        Logger::error("Error checking user registration: " + std::string(e.what()));
        return false;
    }
}

void AuthManager::startRegistration(int64_t userId) {
    Logger::info("Starting registration for user: " + std::to_string(userId));

    // Create temporary user entry
    User user;
    user.id = userId;
    user.step = RegistrationStep::WAITING_FOR_NAME;

    tempUsers_[userId] = user;

    Logger::info("Registration started for user: " + std::to_string(userId));
}

bool AuthManager::processFullName(int64_t userId, const std::string& fullName) {
    Logger::info("Processing full name for user: " + std::to_string(userId) + ", name: " + fullName);

    auto it = tempUsers_.find(userId);
    if (it == tempUsers_.end()) {
        Logger::warning("User not found in temp registration: " + std::to_string(userId));
        return false;
    }

    User& user = it->second;
    parseFullName(fullName, user.firstName, user.lastName);

    if (user.firstName.empty() || user.lastName.empty()) {
        Logger::warning("Invalid full name format for user: " + std::to_string(userId));
        return false;
    }

    user.step = RegistrationStep::WAITING_FOR_PHONE;

    Logger::info("Full name processed for user: " + std::to_string(userId));
    return true;
}

bool AuthManager::processPhoneNumber(int64_t userId, const std::string& phoneNumber) {
    Logger::info("Processing phone number for user: " + std::to_string(userId) + ", phone: " + phoneNumber);

    auto it = tempUsers_.find(userId);
    if (it == tempUsers_.end()) {
        Logger::warning("User not found in temp registration: " + std::to_string(userId));
        return false;
    }

    User& user = it->second;
    user.phoneNumber = phoneNumber;
    user.step = RegistrationStep::COMPLETED;

    // Get current time
    auto now = std::chrono::system_clock::now();
    auto time_t = std::chrono::system_clock::to_time_t(now);
    std::stringstream ss;
    ss << std::put_time(std::localtime(&time_t), "%Y-%m-%d %H:%M:%S");
    user.registeredAt = ss.str();

    // Save to database
    bool success = saveUserToDatabase(user);
    if (success) {
        tempUsers_.erase(userId); // Remove from temporary storage
        Logger::info("User registered successfully: " + std::to_string(userId));
    } else {
        Logger::error("Failed to save user to database: " + std::to_string(userId));
    }

    return success;
}

RegistrationStep AuthManager::getRegistrationStep(int64_t userId) {
    auto it = tempUsers_.find(userId);
    if (it != tempUsers_.end()) {
        return it->second.step;
    }

    if (isUserRegistered(userId)) {
        return RegistrationStep::COMPLETED;
    }

    return RegistrationStep::NONE;
}

User AuthManager::getUser(int64_t userId) {
    if (isUserRegistered(userId)) {
        // Get from database
        return dbManager_->getUser(userId);
    }

    auto it = tempUsers_.find(userId);
    if (it != tempUsers_.end()) {
        return it->second;
    }

    // Return empty user if not found
    User emptyUser;
    emptyUser.id = userId;
    emptyUser.step = RegistrationStep::NONE;
    return emptyUser;
}

bool AuthManager::saveUserToDatabase(const User& user) {
    try {
        return dbManager_->saveUser(user);
    } catch (const std::exception& e) {
        Logger::error("Error saving user to database: " + std::string(e.what()));
        return false;
    }
}

void AuthManager::parseFullName(const std::string& fullName, std::string& firstName, std::string& lastName) {
    std::istringstream iss(fullName);
    std::vector<std::string> parts;
    std::string part;

    while (iss >> part) {
        parts.push_back(part);
    }

    if (parts.size() >= 2) {
        lastName = parts[0];
        firstName = parts[1];
        for (size_t i = 2; i < parts.size(); ++i) {
            firstName += " " + parts[i];
        }
    } else if (parts.size() == 1) {
        lastName = parts[0];
        firstName = "";
    } else {
        lastName = "";
        firstName = "";
    }
}

} // namespace MangaBot
