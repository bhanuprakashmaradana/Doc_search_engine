#include "search.h"

#include <algorithm>
#include <cmath>

namespace ir {

// ---------- Query Processor ----------

QueryProcessor::QueryProcessor(Preprocessor& preprocessor,
                               Vocabulary& vocabulary,
                               TfIdfEngine& tfidfEngine)
    : preprocessorRef(&preprocessor), vocabularyRef(&vocabulary), tfidfEngineRef(&tfidfEngine) {}

QueryVector QueryProcessor::process(const std::string& query) {
    QueryVector qv;
    qv.tokens = preprocessorRef->process(query);

    std::unordered_map<int, int> freqs;
    for (const auto& token : qv.tokens) {
        int termId = vocabularyRef->getTermId(token);
        if (termId != -1) freqs[termId]++;
    }

    double sumSq = 0.0;
    for (const auto& entry : freqs) {
        int termId = entry.first;
        int tf = entry.second;
        if (tf <= 0) continue;

        double tfWeight = 1.0 + std::log(static_cast<double>(tf));
        double idf = tfidfEngineRef->getIdf(termId);
        double w = tfWeight * idf;

        qv.weights[termId] = w;
        sumSq += w * w;
    }

    qv.magnitude = std::sqrt(sumSq);
    return qv;
}

// ---------- Cosine Similarity ----------

std::unordered_map<int, double> CosineSimilarity::computeScores(const QueryVector& qv,
                                                                  const InvertedIndex& index,
                                                                  const TfIdfEngine& tfidf) const {
    std::unordered_map<int, double> dotProducts;
    std::unordered_map<int, double> scores;

    if (qv.magnitude == 0.0) return scores;

    for (const auto& entry : qv.weights) {
        int termId = entry.first;
        double qWeight = entry.second;

        for (const auto& posting : index.getPostings(termId)) {
            double dWeight = tfidf.getDocumentWeight(posting.documentId, termId);
            dotProducts[posting.documentId] += qWeight * dWeight;
        }
    }

    for (const auto& entry : dotProducts) {
        int docId = entry.first;
        double dot = entry.second;
        double mag = tfidf.getDocumentMagnitude(docId);
        if (mag == 0.0) continue;
        scores[docId] = dot / (qv.magnitude * mag);
    }

    return scores;
}

// ---------- Ranking Engine ----------

void RankingEngine::setDocuments(const std::vector<Document>& documents) {
    documentsById.clear();
    for (const auto& doc : documents) {
        documentsById[doc.id] = doc;
    }
}

std::vector<SearchResult> RankingEngine::rank(const std::unordered_map<int, double>& scores,
                                               int topK) const {
    std::vector<SearchResult> results;

    for (const auto& entry : scores) {
        int docId = entry.first;
        double score = entry.second;
        if (score <= 0.0) continue;

        auto it = documentsById.find(docId);
        if (it == documentsById.end()) continue;

        SearchResult r;
        r.id = it->second.id;
        r.title = it->second.title;
        r.snippet = buildSnippet(it->second.content);
        r.score = score;
        results.push_back(r);
    }

    std::sort(results.begin(), results.end(), [](const SearchResult& a, const SearchResult& b) {
        return a.score != b.score ? a.score > b.score : a.id < b.id;
    });

    if (topK >= 0 && static_cast<int>(results.size()) > topK) {
        results.resize(topK);
    }

    return results;
}

std::string RankingEngine::buildSnippet(const std::string& content) const {
    std::string cleaned;
    cleaned.reserve(content.size());

    for (char ch : content) {
        cleaned += (ch == '\n' || ch == '\r' || ch == '\t') ? ' ' : ch;
    }

    return cleaned.size() <= 140 ? cleaned : cleaned.substr(0, 140) + "...";
}

}  // namespace ir
