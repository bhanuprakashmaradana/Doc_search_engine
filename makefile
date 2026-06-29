CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude

SRCS = src/csv_reader.cpp \
       src/preprocessor.cpp \
       src/index.cpp \
       src/search.cpp \
       src/main.cpp

TARGET = search_engine

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

clean:
	rm -f $(TARGET)
