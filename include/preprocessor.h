#pragma once

#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace ir {

struct Document {
    int id = 0;
    std::string title;
    std::string content;
};

struct Posting {
    int documentId = 0;
    int termFrequency = 0;
};

struct QueryVector {
    std::unordered_map<int, double> weights;
    double magnitude = 0.0;
    std::vector<std::string> tokens;
};

struct SearchResult {
    int id = 0;
    std::string title;
    std::string snippet;
    double score = 0.0;
};

class Preprocessor {
public:
    Preprocessor();
    std::vector<std::string> process(std::string text);

private:
    std::string normalize(std::string text);
    bool isStopWord(std::string word);
    std::unordered_set<std::string> stopWords;
};

}  // namespace ir
