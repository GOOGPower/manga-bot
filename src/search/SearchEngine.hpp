#pragma once

#include <vector>
#include <string>

namespace MangaBot {

class DatabaseManager;
class Config;

struct MangaTitle {
    int id;
    std::string title_ru;
    std::string title_en;
    std::string description_ru;
    std::string description_en;
    std::string author;
    std::string publication_status;
    std::string cover_url;
};

class SearchEngine {
private:
    DatabaseManager* dbManager_;
    std::shared_ptr<Config> config_;

public:
    explicit SearchEngine(DatabaseManager* dbManager, std::shared_ptr<Config> config);

    // Search by title (fuzzy search)
    std::vector<MangaTitle> searchByTitle(const std::string& query);

    // Search by category
    std::vector<MangaTitle> searchByCategory(int categoryId);

    // Get fuzzy matches
    std::vector<MangaTitle> getFuzzyMatches(const std::string& query, int limit = 5);

private:
    double calculateLevenshteinDistance(const std::string& str1, const std::string& str2);
    std::string normalizeString(const std::string& input);
};

} // namespace MangaBot
