#pragma once

#include <string>
#include <unordered_map>
#include <vector>

#include "index.h"
#include "preprocessor.h"

namespace ir {

// ---------- Query Processor ----------

class QueryProcessor {
public:
    QueryProcessor(Preprocessor& preprocessor, Vocabulary& vocabulary, TfIdfEngine& tfidfEngine);
    QueryVector process(const std::string& query);

private:
    Preprocessor* preprocessorRef;
    Vocabulary* vocabularyRef;
    TfIdfEngine* tfidfEngineRef;
};

// ---------- Cosine Similarity ----------

class CosineSimilarity {
public:
    std::unordered_map<int, double> computeScores(const QueryVector& queryVector,
                                                   const InvertedIndex& index,
                                                   const TfIdfEngine& tfidfEngine) const;
};

// ---------- Ranking Engine ----------

class RankingEngine {
public:
    void setDocuments(const std::vector<Document>& documents);
    std::vector<SearchResult> rank(const std::unordered_map<int, double>& scores, int topK) const;

private:
    std::string buildSnippet(const std::string& content) const;
    std::unordered_map<int, Document> documentsById;
};

}  // namespace ir
