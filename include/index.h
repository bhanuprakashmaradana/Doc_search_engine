#pragma once

#include <string>
#include <unordered_map>
#include <vector>

#include "preprocessor.h"

namespace ir {

// ---------- Vocabulary ----------

class Vocabulary {
public:
    void build(const std::vector<std::vector<std::string>>& allTokens);
    int getTermId(const std::string& term) const;
    bool hasTerm(const std::string& term) const;
    int size() const;

private:
    std::unordered_map<std::string, int> termToId;
    std::vector<std::string> idToTerm;
};

// ---------- Inverted Index ----------

class InvertedIndex {
public:
    void build(const std::vector<Document>& documents,
               const std::vector<std::vector<std::string>>& allTokens,
               const Vocabulary& vocabulary);

    const std::vector<Posting>& getPostings(int termId) const;
    const std::unordered_map<int, int>& getDocumentTermFrequencies(int documentId) const;
    std::vector<int> getAllTermIds() const;
    const std::vector<int>& getDocumentIds() const;
    int getDocumentFrequency(int termId) const;
    int getDocumentCount() const;

private:
    std::unordered_map<int, std::vector<Posting>> postingsByTerm;
    std::unordered_map<int, std::unordered_map<int, int>> termFrequencyByDocument;
    std::vector<int> documentIds;

    static const std::vector<Posting> emptyPostings;
    static const std::unordered_map<int, int> emptyFrequencies;
};

// ---------- TF-IDF Engine ----------

class TfIdfEngine {
public:
    void build(const InvertedIndex& index);
    double getIdf(int termId) const;
    double getDocumentWeight(int documentId, int termId) const;
    double getDocumentMagnitude(int documentId) const;

private:
    std::unordered_map<int, double> inverseDocumentFrequency;
    std::unordered_map<int, std::unordered_map<int, double>> documentWeights;
    std::unordered_map<int, double> documentMagnitudes;
};

}  // namespace ir
