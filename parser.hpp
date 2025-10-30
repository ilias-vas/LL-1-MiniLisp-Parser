#ifndef PARSER_HPP
#define PARSER_HPP

#include "tokens.hpp"
#include "ast.hpp"
#include <vector>
#include <unordered_map>

enum class SymbolType { TERMINAL, NONTERMINAL };

enum class NonTerm {
    PROGRAM,
    EXPR,
    PAREN_EXPR,
    ARGLIST
};

struct Symbol {
    SymbolType kind;
    TokenType  term;
    NonTerm    nonterm;
};

inline Symbol T(TokenType t) { return Symbol{SymbolType::TERMINAL, t, NonTerm::PROGRAM}; }
inline Symbol N(NonTerm n)   { return Symbol{SymbolType::NONTERMINAL, TokenType::END, n}; }

struct TableKey {
    NonTerm   nt;
    TokenType tt;
    bool operator==(const TableKey &o) const {
        return nt == o.nt && tt == o.tt;
    }
};

struct TableKeyHash {
    std::size_t operator()(const TableKey &k) const {
        return (static_cast<std::size_t>(k.nt) << 16)
             ^ static_cast<std::size_t>(k.tt);
    }
};

class Parser {
public:
    explicit Parser(const std::vector<Token> &tokens);
    Node parse();

private:
    struct PendingAction {
        NonTerm     lhs;
        std::size_t nodeStackSizeBefore;
        std::size_t rhsCount;
    };

    std::vector<Token> tokens;
    std::size_t pos;

    std::unordered_map<TableKey, std::vector<Symbol>, TableKeyHash> table;
    std::vector<PendingAction> actionStack;

    void buildTable();
    Token lookahead() const;
    void advance();

    bool        isOp(TokenType t) const;
    std::string opName(TokenType t) const;
    std::string nontermName(NonTerm n) const;

    void tryReduce(std::vector<Node> &nodeStack);
};

#endif
