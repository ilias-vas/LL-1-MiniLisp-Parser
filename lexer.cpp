#include "lexer.hpp"
#include <cctype>
#include <stdexcept>

Lexer::Lexer(const std::string &src)
    : src(src), pos(0) {}

char Lexer::peek() const {
    if (pos >= src.size()) return '\0';
    return src[pos];
}

char Lexer::get() {
    if (pos >= src.size()) return '\0';
    return src[pos++];
}

void Lexer::skipSpaces() {
    while (std::isspace(static_cast<unsigned char>(peek()))) get();
}

static bool startsWith(const std::string &s, std::size_t pos, const char *pat, std::size_t plen) {
    if (pos + plen > s.size()) return false;
    for (std::size_t i = 0; i < plen; ++i) {
        if (static_cast<unsigned char>(s[pos + i]) != static_cast<unsigned char>(pat[i]))
            return false;
    }
    return true;
}

Token Lexer::number() {
    std::string buf;
    while (std::isdigit(static_cast<unsigned char>(peek()))) {
        buf.push_back(get());
    }
    return Token{TokenType::NUMBER, buf};
}

Token Lexer::identifier() {
    std::string buf;
    while (std::isalnum(static_cast<unsigned char>(peek()))) {
        buf.push_back(get());
    }
    return Token{TokenType::IDENTIFIER, buf};
}

std::vector<Token> Lexer::tokenize() {
    std::vector<Token> toks;
    skipSpaces();
    while (true) {
        if (pos >= src.size()) break;

        // try UTF-8 operators first
        // ×  (C3 97)
        if (startsWith(src, pos, "\xC3\x97", 2)) {
            pos += 2;
            toks.push_back(Token{TokenType::MULT, "×"});
        }
        // λ (CE BB)
        else if (startsWith(src, pos, "\xCE\xBB", 2)) {
            pos += 2;
            toks.push_back(Token{TokenType::LAMBDA, "λ"});
        }
        // ≜ (E2 89 9C)
        else if (startsWith(src, pos, "\xE2\x89\x9C", 3)) {
            pos += 3;
            toks.push_back(Token{TokenType::LET, "≜"});
        }
        // − (E2 88 92)
        else if (startsWith(src, pos, "\xE2\x88\x92", 3)) {
            pos += 3;
            toks.push_back(Token{TokenType::MINUS, "−"});
        }
        else {
            char c = peek();

            if (c == '\0') break;

            if (c == '(') {
                get();
                toks.push_back(Token{TokenType::LPAREN, "("});
            } else if (c == ')') {
                get();
                toks.push_back(Token{TokenType::RPAREN, ")"});
            } else if (c == '+') {
                get();
                toks.push_back(Token{TokenType::PLUS, "+"});
            } else if (c == '=') {
                get();
                toks.push_back(Token{TokenType::EQUALS, "="});
            } else if (c == '?') {
                get();
                toks.push_back(Token{TokenType::CONDITIONAL, "?"});
            } else if (c == '-') {
                // ASCII fallback for minus: treat as MINUS
                get();
                toks.push_back(Token{TokenType::MINUS, "−"});
            } else if (std::isdigit(static_cast<unsigned char>(c))) {
                toks.push_back(number());
            } else if (std::isalpha(static_cast<unsigned char>(c))) {
                toks.push_back(identifier());
            } else if (std::isspace(static_cast<unsigned char>(c))) {
                skipSpaces();
                continue;
            } else {
                // if we get here, it's a byte we don't recognise
                throw std::runtime_error("Unknown character in input");
            }
        }

        skipSpaces();
    }

    toks.push_back(Token{TokenType::END, ""});
    return toks;
}
