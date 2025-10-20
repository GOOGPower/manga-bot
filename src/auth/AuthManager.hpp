#pragma once

#include <string>
#include <vector>

namespace MangaBot {

class DatabaseManager;

enum class RegistrationStep {
    NONE,
    WAITING_FOR_NAME,
    WAITING_FOR_PHONE,
    COMPLETED
};

struct User {
    int64_t id;
    std::string firstName;
    std::string lastName;
    std::string phoneNumber;
    std::string registeredAt;
    RegistrationStep step;
};

class AuthManager {
private:
    DatabaseManager* dbManager_;

    // Temporary registration data (in production, this should be in database)
    std::unordered_map<int64_t, User> tempUsers_;

public:
    explicit AuthManager(DatabaseManager* dbManager);

    // User registration
    bool isUserRegistered(int64_t userId);
    void startRegistration(int64_t userId);
    bool processFullName(int64_t userId, const std::string& fullName);
    bool processPhoneNumber(int64_t userId, const std::string& phoneNumber);
    RegistrationStep getRegistrationStep(int64_t userId);

    // User data
    User getUser(int64_t userId);

private:
    bool saveUserToDatabase(const User& user);
    void parseFullName(const std::string& fullName, std::string& firstName, std::string& lastName);
};

} // namespace MangaBot
