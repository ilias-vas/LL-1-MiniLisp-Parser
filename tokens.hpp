#ifndef TOKENS_HPP
#define TOKENS_HPP

#include <string>

enum class TokenType {
    NUMBER,
    IDENTIFIER,
    LPAREN,     // (
    RPAREN,     // )
    PLUS,       // +
    MULT,       // ×
    EQUALS,     // =
    MINUS,      // − (U+2212) or '-' fallback
    CONDITIONAL, // ?
    LAMBDA,      // λ
    LET,         // ≜
    END
};

struct Token {
    TokenType type;
    std::string lexeme;
};

inline std::string tokenName(TokenType t) {
    switch (t) {
        case TokenType::NUMBER: return "NUMBER";
        case TokenType::IDENTIFIER: return "IDENTIFIER";
        case TokenType::LPAREN: return "(";
        case TokenType::RPAREN: return ")";
        case TokenType::PLUS: return "+";
        case TokenType::MULT: return "×";
        case TokenType::EQUALS: return "=";
        case TokenType::MINUS: return "−";
        case TokenType::CONDITIONAL: return "?";
        case TokenType::LAMBDA: return "λ";
        case TokenType::LET: return "≜";
        case TokenType::END: return "$";
    }
    return "?";
}

#endif
