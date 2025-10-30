# Makefile for MiniLisp LL(1) parser (clang++ C++20)

CXX      := clang++
CXXFLAGS := -std=c++20 -Wall -Wextra -pedantic -g
LDFLAGS  := 
TEST_LIBS := -L/opt/homebrew/lib -I/opt/homebrew/include -lgtest -lgtest_main -pthread


# sources
SRC      := main.cpp lexer.cpp parser.cpp
HDRS     := tokens.hpp ast.hpp lexer.hpp parser.hpp
TEST_SRC := parser_tests.cpp

# targets
all: minilisp

minilisp: $(SRC) $(HDRS)
	$(CXX) $(CXXFLAGS) $(SRC) -o $@

# ------- tests --------
# build test binary
minilisp_tests: lexer.cpp parser.cpp $(HDRS) $(TEST_SRC)
	$(CXX) $(CXXFLAGS) lexer.cpp parser.cpp $(TEST_SRC) $(TEST_LIBS) -o $@

# run tests
test: minilisp_tests
	./minilisp_tests

# ------- cleanup -------
clean:
	rm -f minilisp minilisp_tests
