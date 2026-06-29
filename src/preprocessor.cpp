#include "preprocessor.h"

#include <cctype>
#include <sstream>

namespace ir {

Preprocessor::Preprocessor() {
    stopWords = {
        "a",     "an",    "and",   "are",   "as",    "at",    "be",   "by",
        "for",   "from",  "has",   "he",    "in",    "is",    "it",   "its",
        "of",    "on",    "that",  "the",   "to",    "was",   "were", "will",
        "with",  "this",  "these", "those", "or",    "not",   "can",  "you",
        "your",  "into",  "about", "than",  "then",  "them",  "they", "their",
        "what",  "when",  "where", "which", "who",   "why",   "how",  "all",
        "any",   "each",  "few",   "more",  "most",  "other", "some", "such"
    };
}

std::vector<std::string> Preprocessor::process(std::string text) {
    std::vector<std::string> tokens;
    std::string cleaned = normalize(text);
    std::stringstream stream(cleaned);
    std::string word;

    while (stream >> word) {
        if (!word.empty() && !isStopWord(word)) {
            tokens.push_back(word);
        }
    }

    return tokens;
}

std::string Preprocessor::normalize(std::string text) {
    std::string cleaned;
    cleaned.reserve(text.size());

    for (std::size_t i = 0; i < text.size(); i++) {
        unsigned char ch = static_cast<unsigned char>(text[i]);
        cleaned += std::isalnum(ch) ? static_cast<char>(std::tolower(ch)) : ' ';
    }

    return cleaned;
}

bool Preprocessor::isStopWord(std::string word) {
    return stopWords.count(word) > 0;
}

}  // namespace ir
