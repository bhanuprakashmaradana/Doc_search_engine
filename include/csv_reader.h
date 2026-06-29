#pragma once

#include <string>
#include <vector>

#include "preprocessor.h"

namespace ir {

class CsvReader {
public:
    std::vector<Document> readDocuments(const std::string& filePath);

private:
    Document makeDocument(const std::vector<std::string>& cells, int fallbackId);
    std::vector<std::string> parseRow(const std::string& row);
    std::string trim(const std::string& text);
    bool rowHasUnclosedQuote(const std::string& row);
    bool looksLikeHeader(const std::vector<std::string>& cells);
    int parseDocumentId(const std::string& text, int fallbackId);
};

}  // namespace ir
