# Архитектура Telegram-бота для чтения манги

## Обзор системы

Высокопроизводительный Telegram-бот на C++17+ для чтения манги с модульной архитектурой и асинхронной обработкой I/O.

## Технологический стек

### Основные технологии
- **Язык**: C++17 или выше
- **Telegram API**: tgbot-cpp
- **HTTP/JSON**: cpr + nlohmann/json
- **База данных**: SQLite3
- **Обработка изображений**: OpenCV или ImageMagick (Magick++)

### Дополнительные библиотеки
- **Асинхронность**: std::async, std::future
- **Логирование**: spdlog
- **Конфигурация**: INI-файлы или JSON

## Архитектурные компоненты

### 1. Основная структура приложения

```
MangaBot/
├── src/
│   ├── main.cpp                    # Точка входа
│   ├── bot/
│   │   ├── TelegramBot.hpp         # Основной класс бота
│   │   ├── TelegramBot.cpp
│   │   ├── MessageHandler.hpp      # Обработчик сообщений
│   │   ├── MessageHandler.cpp
│   │   └── KeyboardManager.hpp     # Управление клавиатурами
│   ├── auth/
│   │   ├── AuthManager.hpp         # Аутентификация пользователей
│   │   └── AuthManager.cpp
│   ├── manga/
│   │   ├── MangaAPIParser.hpp      # Парсер API манги (заглушка)
│   │   ├── MangaAPIParser.cpp
│   │   ├── ImageProcessor.hpp      # Обработка изображений
│   │   ├── ImageProcessor.cpp
│   │   └── ChapterMerger.hpp       # Склейка глав
│   ├── database/
│   │   ├── DatabaseManager.hpp     # Управление БД
│   │   ├── DatabaseManager.cpp
│   │   ├── UserRepository.hpp      # Репозиторий пользователей
│   │   ├── MangaRepository.hpp     # Репозиторий манги
│   │   └── migrations/             # SQL-миграции
│   ├── search/
│   │   ├── SearchEngine.hpp        # Поисковый движок
│   │   ├── SearchEngine.cpp
│   │   └── FuzzyMatcher.hpp        # Нечеткий поиск
│   ├── library/
│   │   ├── LibraryManager.hpp      # Управление библиотекой
│   │   └── LibraryManager.cpp
│   └── utils/
│       ├── Logger.hpp              # Логирование
│       ├── Config.hpp              # Конфигурация
│       └── AsyncDownloader.hpp     # Асинхронная загрузка
├── include/                        # Заголовочные файлы
├── data/
│   └── manga_bot.db               # База данных SQLite
├── config/
│   └── bot_config.ini             # Конфигурация
└── CMakeLists.txt                 # Система сборки
```

### 2. Основные классы и их взаимодействие

#### 2.1 TelegramBot (Главный класс)
```cpp
class TelegramBot {
private:
    std::unique_ptr<TgBot::Bot> bot;
    std::unique_ptr<MessageHandler> messageHandler;
    std::unique_ptr<DatabaseManager> dbManager;
    std::unique_ptr<AuthManager> authManager;
    
public:
    void start();
    void stop();
    void setupHandlers();
};
```

#### 2.2 MessageHandler (Обработчик сообщений)
```cpp
class MessageHandler {
private:
    std::shared_ptr<AuthManager> authManager;
    std::shared_ptr<LibraryManager> libraryManager;
    std::shared_ptr<SearchEngine> searchEngine;
    std::shared_ptr<MangaAPIParser> mangaParser;
    
public:
    void handleStart(TgBot::Message::Ptr message);
    void handleSearch(TgBot::Message::Ptr message);
    void handleLibrary(TgBot::Message::Ptr message);
    void handleCallbackQuery(TgBot::CallbackQuery::Ptr query);
};
```

#### 2.3 AuthManager (Аутентификация)
```cpp
class AuthManager {
private:
    std::shared_ptr<UserRepository> userRepo;
    
public:
    bool isUserRegistered(int64_t userId);
    void startRegistration(int64_t userId);
    RegistrationStep getRegistrationStep(int64_t userId);
    void processRegistrationStep(int64_t userId, const std::string& data);
};
```

#### 2.4 MangaAPIParser (Парсер манги)
```cpp
class MangaAPIParser {
public:
    std::vector<std::string> getChapterPages(int chapterId);
    std::future<std::vector<uint8_t>> downloadImage(const std::string& url);
    MangaInfo getMangaInfo(int mangaId);
};
```

#### 2.5 ImageProcessor (Обработка изображений)
```cpp
class ImageProcessor {
public:
    std::vector<uint8_t> mergeImagesVertically(
        const std::vector<std::vector<uint8_t>>& images
    );
    std::vector<uint8_t> compressImage(
        const std::vector<uint8_t>& image, 
        int quality = 85
    );
    cv::Mat loadImageFromMemory(const std::vector<uint8_t>& data);
};
```

#### 2.6 SearchEngine (Поисковый движок)
```cpp
class SearchEngine {
private:
    std::shared_ptr<MangaRepository> mangaRepo;
    std::unique_ptr<FuzzyMatcher> fuzzyMatcher;
    
public:
    std::vector<MangaTitle> searchByTitle(const std::string& query);
    std::vector<MangaTitle> searchByCategory(int categoryId);
    std::vector<MangaTitle> getFuzzyMatches(const std::string& query, int limit = 5);
};
```

### 3. Схема базы данных

#### 3.1 Таблицы
```sql
-- Пользователи
CREATE TABLE users (
    id INTEGER PRIMARY KEY,           -- Telegram User ID
    first_name TEXT NOT NULL,
    last_name TEXT NOT NULL,
    phone_number TEXT,
    registered_at TEXT NOT NULL,
    registration_step INTEGER DEFAULT 0
);

-- Тайтлы манги
CREATE TABLE manga_titles (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    title_ru TEXT NOT NULL,
    title_en TEXT,
    description_ru TEXT,
    description_en TEXT,
    author TEXT,
    publication_status TEXT CHECK(publication_status IN ('ONGOING', 'COMPLETED', 'PAUSED')),
    cover_url TEXT
);

-- Главы манги
CREATE TABLE manga_chapters (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    manga_id INTEGER NOT NULL,
    chapter_number REAL NOT NULL,
    title TEXT,
    release_date TEXT,
    FOREIGN KEY (manga_id) REFERENCES manga_titles(id)
);

-- Категории
CREATE TABLE categories (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    name_ru TEXT UNIQUE NOT NULL,
    name_en TEXT UNIQUE
);

-- Связь манги и категорий (Many-to-Many)
CREATE TABLE manga_category (
    manga_id INTEGER NOT NULL,
    category_id INTEGER NOT NULL,
    PRIMARY KEY (manga_id, category_id),
    FOREIGN KEY (manga_id) REFERENCES manga_titles(id),
    FOREIGN KEY (category_id) REFERENCES categories(id)
);

-- Пользовательские данные (закладки и история)
CREATE TABLE user_data (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    user_id INTEGER NOT NULL,
    manga_id INTEGER NOT NULL,
    last_chapter_id INTEGER,
    bookmark_status TEXT CHECK(bookmark_status IN ('ЧИТАЮ', 'В ПЛАНАХ', 'ПРОЧИТАНО', 'НЕ ИНТЕРЕСНО')),
    last_viewed_at TEXT,
    FOREIGN KEY (user_id) REFERENCES users(id),
    FOREIGN KEY (manga_id) REFERENCES manga_titles(id),
    FOREIGN KEY (last_chapter_id) REFERENCES manga_chapters(id),
    UNIQUE(user_id, manga_id)
);
```

### 4. Поток выполнения основных операций

#### 4.1 Регистрация пользователя
```
1. Пользователь отправляет /start
2. AuthManager проверяет наличие user_id в БД
3. Если не найден:
   a. Запрос имени и фамилии
   b. Запрос номера телефона (KeyboardButton::request_contact)
   c. Сохранение в БД
4. Переход к главному меню
```

#### 4.2 Чтение главы манги
```
1. Пользователь выбирает тайтл → главу
2. MangaAPIParser получает список URL страниц
3. AsyncDownloader загружает изображения параллельно
4. ImageProcessor склеивает изображения вертикально
5. Сжатие итогового изображения
6. Отправка пользователю через Telegram API
7. Обновление истории просмотров в БД
```

#### 4.3 Поиск манги
```
1. Пользователь вводит поисковый запрос
2. SearchEngine выполняет:
   a. Точный поиск по названию
   b. Нечеткий поиск (Fuzzy matching)
3. Возврат топ-5 результатов
4. Отображение с Inline-клавиатурой
```

### 5. Управление состоянием и сессиями

#### 5.1 UserSession
```cpp
struct UserSession {
    int64_t userId;
    RegistrationStep regStep;
    SearchState searchState;
    int currentMangaId;
    int currentChapterId;
    std::chrono::system_clock::time_point lastActivity;
};
```

#### 5.2 SessionManager
```cpp
class SessionManager {
private:
    std::unordered_map<int64_t, UserSession> sessions;
    std::mutex sessionsMutex;
    
public:
    UserSession& getSession(int64_t userId);
    void updateSession(int64_t userId, const UserSession& session);
    void cleanupInactiveSessions();
};
```

### 6. Асинхронная обработка

#### 6.1 Пул потоков для загрузки изображений
```cpp
class AsyncDownloader {
private:
    std::shared_ptr<ThreadPool> threadPool;
    
public:
    std::vector<std::future<std::vector<uint8_t>>> downloadImages(
        const std::vector<std::string>& urls
    );
};
```

#### 6.2 Очередь задач обработки
```cpp
class TaskQueue {
private:
    std::queue<std::function<void()>> tasks;
    std::mutex queueMutex;
    std::condition_variable cv;
    std::vector<std::thread> workers;
    
public:
    void enqueue(std::function<void()> task);
    void start(size_t numWorkers = 4);
    void stop();
};
```

### 7. Интерфейс пользователя

#### 7.1 Главное меню (Reply Keyboard)
```
[🔍 Поиск] [📚 Библиотека]
[📖 Последний тайтл] [⚙️ Настройки]
```

#### 7.2 Меню тайтла (Inline Keyboard)
```
[📖 Читать] [⭐ Закладка]
[📊 Информация] [🔙 Назад]
```

#### 7.3 Меню закладок (Inline Keyboard)
```
[📖 ЧИТАЮ] [📋 В ПЛАНАХ]
[✅ ПРОЧИТАНО] [❌ НЕ ИНТЕРЕСНО]
```

### 8. Конфигурация и развертывание

#### 8.1 Файл конфигурации (bot_config.ini)
```ini
[bot]
token = YOUR_BOT_TOKEN
webhook_url = 
max_connections = 40

[database]
path = data/manga_bot.db
connection_pool_size = 10

[image_processing]
max_image_width = 1200
compression_quality = 85
max_chapter_size_mb = 50

[performance]
thread_pool_size = 8
session_timeout_minutes = 30
```

#### 8.2 CMakeLists.txt
```cmake
cmake_minimum_required(VERSION 3.16)
project(MangaBot)

set(CMAKE_CXX_STANDARD 17)

find_package(PkgConfig REQUIRED)
find_package(OpenCV REQUIRED)
find_package(SQLite3 REQUIRED)

# Подключение библиотек
target_link_libraries(MangaBot 
    TgBot 
    ${OpenCV_LIBS} 
    SQLite::SQLite3 
    cpr::cpr
)
```

### 9. Безопасность и производительность

#### 9.1 Меры безопасности
- Валидация входных данных
- Ограничение размера загружаемых изображений
- Rate limiting для предотвращения спама
- Санитизация SQL-запросов (prepared statements)

#### 9.2 Оптимизация производительности
- Кэширование часто запрашиваемых данных
- Пул соединений к БД
- Асинхронная загрузка и обработка изображений
- Сжатие изображений перед отправкой
- Индексы в БД для быстрого поиска

### 10. Мониторинг и логирование

#### 10.1 Система логирования
```cpp
class Logger {
public:
    static void info(const std::string& message);
    static void warning(const std::string& message);
    static void error(const std::string& message);
    static void debug(const std::string& message);
};
```

#### 10.2 Метрики
- Количество активных пользователей
- Время обработки запросов
- Использование памяти и CPU
- Количество ошибок

## Заключение

Данная архитектура обеспечивает:
- **Модульность**: Четкое разделение ответственности между компонентами
- **Масштабируемость**: Возможность горизонтального масштабирования
- **Производительность**: Асинхронная обработка и оптимизация ресурсов
- **Надежность**: Обработка ошибок и восстановление после сбоев
- **Поддерживаемость**: Чистый код и документированные интерфейсы

Архитектура готова к реализации и может быть расширена дополнительными функциями по мере необходимости.
