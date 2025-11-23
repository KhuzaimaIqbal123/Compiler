CXX = g++
CXXFLAGS = -std=c++17 -Wall -Iinclude

# Add all source files including the new scope.cpp
SRC = src/main.cpp src/manual_lexer.cpp src/regex_lexer.cpp src/parser.cpp src/scope.cpp
OBJ = $(SRC:.cpp=.o)
TARGET = build/lexer_app

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJ)
	@mkdir -p build
	$(CXX) $(CXXFLAGS) -o $@ $(OBJ)

src/%.o: src/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f src/*.o
	rm -f build/lexer_app
