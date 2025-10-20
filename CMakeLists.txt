cmake_minimum_required(VERSION 3.16)
project(MangaBot VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find required packages
find_package(PkgConfig REQUIRED)
find_package(Threads REQUIRED)

# Find SQLite3
find_package(SQLite3 REQUIRED)

# Find OpenCV (for image processing)
find_package(OpenCV REQUIRED)

# Find TgBot
find_package(TgBot REQUIRED)

# Find CPR (for HTTP requests)
find_package(cpr REQUIRED)

# Find nlohmann_json
find_package(nlohmann_json REQUIRED)

# Include directories
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/src)

# Source files
set(SOURCES
    src/main.cpp
    src/bot/TelegramBot.cpp
    src/bot/MessageHandler.cpp
    src/auth/AuthManager.cpp
    src/database/DatabaseManager.cpp
    src/utils/Logger.cpp
    src/utils/Config.cpp
    # Add more source files as they are created
)

# Header files (for IDE support)
set(HEADERS
    src/bot/TelegramBot.hpp
    src/bot/MessageHandler.hpp
    src/auth/AuthManager.hpp
    src/database/DatabaseManager.hpp
    src/utils/Logger.hpp
    src/utils/Config.hpp
)

# Create executable
add_executable(manga_bot ${SOURCES} ${HEADERS})

# Link libraries
target_link_libraries(manga_bot
    TgBot::TgBot
    ${SQLite3_LIBRARIES}
    ${OpenCV_LIBS}
    cpr::cpr
    nlohmann_json::nlohmann_json
    Threads::Threads
)

# Compiler flags
target_compile_options(manga_bot PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -O2
)

# Copy config file to build directory
configure_file(${CMAKE_CURRENT_SOURCE_DIR}/config/bot_config.ini
               ${CMAKE_CURRENT_BINARY_DIR}/bot_config.ini COPYONLY)

# Create data directory
file(MAKE_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/data)

# Installation
install(TARGETS manga_bot DESTINATION bin)
install(FILES config/bot_config.ini DESTINATION etc/manga_bot)
install(DIRECTORY data/ DESTINATION share/manga_bot/data)

# Testing (if tests are added later)
# enable_testing()
# add_subdirectory(tests)

# Package configuration
set(CPACK_PACKAGE_NAME "manga-bot")
set(CPACK_PACKAGE_VERSION ${PROJECT_VERSION})
set(CPACK_PACKAGE_DESCRIPTION "Telegram bot for reading manga")
set(CPACK_PACKAGE_VENDOR "MangaBot Team")
set(CPACK_PACKAGE_CONTACT "contact@mangabot.com")

include(CPack)
