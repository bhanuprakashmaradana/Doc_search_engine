#include "csv_reader.h"

#include <cctype>
#include <fstream>
#include <stdexcept>

namespace ir {

std::vector<Document> CsvReader::readDocuments(const std::string& filePath) {
    std::ifstream file(filePath);
    if (!file.is_open()) {
        throw std::runtime_error("Could not open CSV file: " + filePath);
    }

    std::vector<Document> documents;
    std::string currentLine;
    std::string currentRow;
    bool headerChecked = false;
    int fallbackId = 1;

    while (std::getline(file, currentLine)) {
        if (!currentRow.empty()) currentRow += "\n";
        currentRow += currentLine;

        if (rowHasUnclosedQuote(currentRow)) continue;

        std::vector<std::string> cells = parseRow(currentRow);
        currentRow.clear();

        if (cells.empty()) continue;

        if (!headerChecked) {
            headerChecked = true;
            if (looksLikeHeader(cells)) continue;
        }

        documents.push_back(makeDocument(cells, fallbackId));
        fallbackId++;
    }

    if (!currentRow.empty()) {
        std::vector<std::string> cells = parseRow(currentRow);
        if (!cells.empty() && !looksLikeHeader(cells)) {
            documents.push_back(makeDocument(cells, fallbackId));
        }
    }

    return documents;
}

ir::Document CsvReader::makeDocument(const std::vector<std::string>& cells, int fallbackId) {
    Document doc;
    doc.id = parseDocumentId(cells[0], fallbackId);
    if (cells.size() >= 2) doc.title = trim(cells[1]);
    if (cells.size() >= 3) doc.content = trim(cells[2]);
    else if (cells.size() == 2) doc.content = trim(cells[1]);
    return doc;
}

std::vector<std::string> CsvReader::parseRow(const std::string& row) {
    std::vector<std::string> cells;
    std::string cell;
    bool inQuotes = false;

    for (std::size_t i = 0; i < row.size(); i++) {
        char ch = row[i];
        if (ch == '"') {
            if (inQuotes && i + 1 < row.size() && row[i + 1] == '"') {
                cell += '"';
                i++;
            } else {
                inQuotes = !inQuotes;
            }
        } else if (ch == ',' && !inQuotes) {
            cells.push_back(trim(cell));
            cell.clear();
        } else {
            cell += ch;
        }
    }

    cells.push_back(trim(cell));
    return cells;
}

std::string CsvReader::trim(const std::string& text) {
    std::size_t start = 0;
    std::size_t end = text.size();
    while (start < end && std::isspace(static_cast<unsigned char>(text[start]))) start++;
    while (end > start && std::isspace(static_cast<unsigned char>(text[end - 1]))) end--;
    return text.substr(start, end - start);
}

bool CsvReader::rowHasUnclosedQuote(const std::string& row) {
    bool inQuotes = false;
    for (std::size_t i = 0; i < row.size(); i++) {
        if (row[i] != '"') continue;
        if (i + 1 < row.size() && row[i + 1] == '"') { i++; continue; }
        inQuotes = !inQuotes;
    }
    return inQuotes;
}

bool CsvReader::looksLikeHeader(const std::vector<std::string>& cells) {
    if (cells.empty()) return false;
    std::string lower;
    for (char c : cells[0]) lower += static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return lower == "id" || lower == "doc_id" || lower == "document_id";
}

int CsvReader::parseDocumentId(const std::string& text, int fallbackId) {
    try { return std::stoi(trim(text)); }
    catch (...) { return fallbackId; }
}

}  // namespace ir
