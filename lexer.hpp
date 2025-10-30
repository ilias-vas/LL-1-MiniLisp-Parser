#ifndef LEXER_HPP
#define LEXER_HPP

#include "tokens.hpp"
#include <string>
#include <vector>

class Lexer {
public:
    explicit Lexer(const std::string &src);
    std::vector<Token> tokenize();

private:
    std::string src;
    std::size_t pos;

    char peek() const;
    char get();
    void skipSpaces();
    Token number();
    Token identifier();
};

#endif
