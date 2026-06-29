#include "index.h"

#include <algorithm>
#include <cmath>

namespace ir {

// ---------- Static members ----------

const std::vector<Posting> InvertedIndex::emptyPostings;
const std::unordered_map<int, int> InvertedIndex::emptyFrequencies;

// ---------- Vocabulary ----------

void Vocabulary::build(const std::vector<std::vector<std::string>>& allTokens) {
    termToId.clear();
    idToTerm.clear();

    for (const auto& tokens : allTokens) {
        for (const auto& term : tokens) {
            if (termToId.count(term) == 0) {
                termToId[term] = static_cast<int>(idToTerm.size());
                idToTerm.push_back(term);
            }
        }
    }
}

int Vocabulary::getTermId(const std::string& term) const {
    auto it = termToId.find(term);
    return it == termToId.end() ? -1 : it->second;
}

bool Vocabulary::hasTerm(const std::string& term) const {
    return termToId.count(term) > 0;
}

int Vocabulary::size() const {
    return static_cast<int>(idToTerm.size());
}

// ---------- Inverted Index ----------

void InvertedIndex::build(const std::vector<Document>& documents,
                          const std::vector<std::vector<std::string>>& allTokens,
                          const Vocabulary& vocabulary) {
    postingsByTerm.clear();
    termFrequencyByDocument.clear();
    documentIds.clear();

    std::size_t count = std::min(documents.size(), allTokens.size());

    for (std::size_t i = 0; i < count; i++) {
        const Document& doc = documents[i];
        const std::vector<std::string>& tokens = allTokens[i];
        std::unordered_map<int, int> localFreq;

        for (const auto& token : tokens) {
            int termId = vocabulary.getTermId(token);
            if (termId != -1) {
                localFreq[termId]++;
            }
        }

        termFrequencyByDocument[doc.id] = localFreq;
        documentIds.push_back(doc.id);

        for (const auto& entry : localFreq) {
            postingsByTerm[entry.first].push_back({doc.id, entry.second});
        }
    }

    for (auto& entry : postingsByTerm) {
        auto& postings = entry.second;
        std::sort(postings.begin(), postings.end(),
                  [](const Posting& a, const Posting& b) { return a.documentId < b.documentId; });
    }
}

const std::vector<Posting>& InvertedIndex::getPostings(int termId) const {
    auto it = postingsByTerm.find(termId);
    return it == postingsByTerm.end() ? emptyPostings : it->second;
}

const std::unordered_map<int, int>& InvertedIndex::getDocumentTermFrequencies(int documentId) const {
    auto it = termFrequencyByDocument.find(documentId);
    return it == termFrequencyByDocument.end() ? emptyFrequencies : it->second;
}

std::vector<int> InvertedIndex::getAllTermIds() const {
    std::vector<int> ids;
    ids.reserve(postingsByTerm.size());
    for (const auto& entry : postingsByTerm) {
        ids.push_back(entry.first);
    }
    std::sort(ids.begin(), ids.end());
    return ids;
}

const std::vector<int>& InvertedIndex::getDocumentIds() const {
    return documentIds;
}

int InvertedIndex::getDocumentFrequency(int termId) const {
    auto it = postingsByTerm.find(termId);
    return it == postingsByTerm.end() ? 0 : static_cast<int>(it->second.size());
}

int InvertedIndex::getDocumentCount() const {
    return static_cast<int>(documentIds.size());
}

// ---------- TF-IDF Engine ----------

void TfIdfEngine::build(const InvertedIndex& index) {
    inverseDocumentFrequency.clear();
    documentWeights.clear();
    documentMagnitudes.clear();

    const std::vector<int> termIds = index.getAllTermIds();
    const std::vector<int>& documentIds = index.getDocumentIds();
    int totalDocs = index.getDocumentCount();

    for (int termId : termIds) {
        int df = index.getDocumentFrequency(termId);
        if (df == 0) {
            inverseDocumentFrequency[termId] = 0.0;
            continue;
        }
        double idf = std::log(static_cast<double>(totalDocs + 1) / static_cast<double>(df + 1)) + 1.0;
        inverseDocumentFrequency[termId] = idf;
    }

    for (int docId : documentIds) {
        const auto& freqs = index.getDocumentTermFrequencies(docId);
        double sumSq = 0.0;

        for (const auto& entry : freqs) {
            int termId = entry.first;
            int tf = entry.second;
            if (tf <= 0) continue;

            double tfWeight = 1.0 + std::log(static_cast<double>(tf));
            double idf = getIdf(termId);
            double w = tfWeight * idf;

            documentWeights[docId][termId] = w;
            sumSq += w * w;
        }

        documentMagnitudes[docId] = std::sqrt(sumSq);
    }
}

double TfIdfEngine::getIdf(int termId) const {
    auto it = inverseDocumentFrequency.find(termId);
    return it == inverseDocumentFrequency.end() ? 0.0 : it->second;
}

double TfIdfEngine::getDocumentWeight(int documentId, int termId) const {
    auto docIt = documentWeights.find(documentId);
    if (docIt == documentWeights.end()) return 0.0;
    auto termIt = docIt->second.find(termId);
    return termIt == docIt->second.end() ? 0.0 : termIt->second;
}

double TfIdfEngine::getDocumentMagnitude(int documentId) const {
    auto it = documentMagnitudes.find(documentId);
    return it == documentMagnitudes.end() ? 0.0 : it->second;
}

}  // namespace ir
