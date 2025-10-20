#include "SearchEngine.hpp"
#include "../database/DatabaseManager.hpp"
#include "../utils/Config.hpp"
#include "../utils/Logger.hpp"

namespace MangaBot {

SearchEngine::SearchEngine(DatabaseManager* dbManager, std::shared_ptr<Config> config)
    : dbManager_(dbManager), config_(config) {
    Logger::info("SearchEngine initialized");
}

std::vector<MangaTitle> SearchEngine::searchByTitle(const std::string& query) {
    Logger::info("Searching for manga by title: " + query);

    if (query.empty()) {
        return {};
    }

    // Get fuzzy matches
    return getFuzzyMatches(query, 5);
}

std::vector<MangaTitle> SearchEngine::searchByCategory(int categoryId) {
    Logger::info("Searching for manga by category ID: " + std::to_string(categoryId));

    return dbManager_->getMangaByCategory(categoryId);
}

std::vector<MangaTitle> SearchEngine::getFuzzyMatches(const std::string& query, int limit) {
    Logger::info("Getting fuzzy matches for: " + query + " (limit: " + std::to_string(limit) + ")");

    std::vector<MangaTitle> results;

    // For now, return empty results (stub implementation)
    // In a real implementation, this would:
    // 1. Get all manga titles from database
    // 2. Calculate similarity scores using Levenshtein distance
    // 3. Return top matches

    return results;
}

double SearchEngine::calculateLevenshteinDistance(const std::string& str1, const std::string& str2) {
    // Simplified Levenshtein distance calculation
    size_t len1 = str1.length();
    size_t len2 = str2.length();

    if (len1 == 0) return len2;
    if (len2 == 0) return len1;

    std::vector<std::vector<double>> matrix(len1 + 1, std::vector<double>(len2 + 1));

    for (size_t i = 0; i <= len1; ++i) matrix[i][0] = i;
    for (size_t j = 0; j <= len2; ++j) matrix[0][j] = j;

    for (size_t i = 1; i <= len1; ++i) {
        for (size_t j = 1; j <= len2; ++j) {
            double cost = (str1[i-1] == str2[j-1]) ? 0 : 1;
            matrix[i][j] = std::min({
                matrix[i-1][j] + 1,      // deletion
                matrix[i][j-1] + 1,      // insertion
                matrix[i-1][j-1] + cost  // substitution
            });
        }
    }

    return matrix[len1][len2];
}

std::string SearchEngine::normalizeString(const std::string& input) {
    std::string result;

    // Simple transliteration (from previous example)
    std::string translitTable[256] = {0};
    // Initialize transliteration table...

    for (char c : input) {
        char lower = std::tolower(c);
        // Apply transliteration...
        result += lower;
    }

    return result;
}

} // namespace MangaBot
