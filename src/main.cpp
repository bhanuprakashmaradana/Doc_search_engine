#include <exception>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

#include "csv_reader.h"
#include "index.h"
#include "preprocessor.h"
#include "search.h"

namespace {

void printWelcome() {
    std::cout << "Document Search Engine (C++17)\n";
    std::cout << "Commands: help, stats, exit\n\n";
}

void printHelp() {
    std::cout << "Type a query to search documents.\n";
    std::cout << "Commands:\n";
    std::cout << "  help  - show commands\n";
    std::cout << "  stats - show corpus statistics\n";
    std::cout << "  exit  - quit\n\n";
}

void printStats(int docCount, int vocabSize) {
    std::cout << "Indexed documents : " << docCount << "\n";
    std::cout << "Vocabulary size   : " << vocabSize << "\n\n";
}

void printResults(const std::vector<ir::SearchResult>& results) {
    if (results.empty()) {
        std::cout << "No relevant documents found.\n\n";
        return;
    }
    std::cout << "Top results:\n";
    for (std::size_t i = 0; i < results.size(); i++) {
        const auto& r = results[i];
        std::cout << i + 1 << ". [" << r.id << "] " << r.title << "\n";
        std::cout << "   Score   : " << std::fixed << std::setprecision(4) << r.score << "\n";
        std::cout << "   Snippet : " << r.snippet << "\n";
    }
    std::cout << "\n";
}

std::vector<std::vector<std::string>> buildTokenMatrix(const std::vector<ir::Document>& documents,
                                                        ir::Preprocessor& preprocessor) {
    std::vector<std::vector<std::string>> allTokens;
    allTokens.reserve(documents.size());
    for (const auto& doc : documents) {
        allTokens.push_back(preprocessor.process(doc.title + " " + doc.content));
    }
    return allTokens;
}

}  // namespace

int main(int argc, char* argv[]) {
    std::string csvPath = "data/documents.csv";
    if (argc >= 2) csvPath = argv[1];

    try {
        ir::CsvReader csvReader;
        ir::Preprocessor preprocessor;
        ir::Vocabulary vocabulary;
        ir::InvertedIndex invertedIndex;
        ir::TfIdfEngine tfidfEngine;
        ir::RankingEngine rankingEngine;
        ir::CosineSimilarity cosineSimilarity;

        std::vector<ir::Document> documents = csvReader.readDocuments(csvPath);

        if (documents.empty()) {
            std::cout << "No documents found in: " << csvPath << "\n";
            return 0;
        }

        auto allTokens = buildTokenMatrix(documents, preprocessor);
        vocabulary.build(allTokens);
        invertedIndex.build(documents, allTokens, vocabulary);
        tfidfEngine.build(invertedIndex);
        rankingEngine.setDocuments(documents);

        ir::QueryProcessor queryProcessor(preprocessor, vocabulary, tfidfEngine);

        printWelcome();
        printStats(static_cast<int>(documents.size()), vocabulary.size());

        std::string query;
        while (true) {
            std::cout << "search> ";
            if (!std::getline(std::cin, query)) break;

            if (query == "exit") break;
            if (query == "help") { printHelp(); continue; }
            if (query == "stats") { printStats(static_cast<int>(documents.size()), vocabulary.size()); continue; }
            if (query.empty()) { std::cout << "Enter a non-empty query.\n\n"; continue; }

            ir::QueryVector qv = queryProcessor.process(query);
            if (qv.weights.empty()) {
                std::cout << "No query terms matched the vocabulary.\n\n";
                continue;
            }

            auto scores = cosineSimilarity.computeScores(qv, invertedIndex, tfidfEngine);
            printResults(rankingEngine.rank(scores, 5));
        }

        std::cout << "Goodbye.\n";
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
