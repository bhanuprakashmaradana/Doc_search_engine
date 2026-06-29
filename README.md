# Document Search Engine

A command-line ranked document retrieval system written in C++17. Given a text query, it returns the top 5 most relevant documents from the corpus using TF-IDF weighting and Cosine Similarity.

## How it works

The engine builds an **Inverted Index** over the corpus at startup — mapping each vocabulary term to the list of documents containing it. At query time, only documents matching query terms are scored, avoiding a full corpus scan.

Scoring uses **TF-IDF**:
- **TF (log-normalized):** `1 + log(tf)` — rewards term frequency without over-weighting repetition
- **IDF (smoothed):** `log((N+1)/(df+1)) + 1` — rewards terms that are rare across the corpus
- **Cosine Similarity** normalizes scores by document length so longer documents don't dominate

## Project Structure

```
document_search_engine/
├── include/
│   ├── preprocessor.h   # types + Preprocessor
│   ├── index.h          # Vocabulary, InvertedIndex, TfIdfEngine
│   ├── search.h         # QueryProcessor, CosineSimilarity, RankingEngine
│   └── csv_reader.h     # CsvReader
├── src/
│   ├── preprocessor.cpp
│   ├── index.cpp
│   ├── search.cpp
│   ├── csv_reader.cpp
│   └── main.cpp
├── data/
│   └── documents.csv    # corpus (2913 LeetCode problems)
└── makefile
```

## Build & Run

**Requirements:** g++ with C++17 support

```bash
make
./search_engine
```

Optionally pass a custom CSV path:
```bash
./search_engine path/to/your/corpus.csv
```

## CSV Format

The corpus CSV must have columns: `id, title, content`

```
id,title,content
1,Two Sum,"Given an array of integers nums..."
```

## Usage

```
Document Search Engine (C++17)
Commands: help, stats, exit

Indexed documents : 2913
Vocabulary size   : 6103

search> binary search tree
Top results:
1. [637] Average of Levels in Binary Tree
   Score   : 0.6239
   Snippet : Example 1 Example 2 Constraints difficulty Easy ...
...

search> exit
Goodbye.
```

## Commands

| Command | Description |
|---------|-------------|
| `<query>` | Search and return top 5 results |
| `stats` | Show indexed document and vocabulary count |
| `help` | Show available commands |
| `exit` | Quit |
