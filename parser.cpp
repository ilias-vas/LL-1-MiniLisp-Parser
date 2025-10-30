#include "parser.hpp"
#include <stdexcept>
#include <algorithm>

Parser::Parser(const std::vector<Token> &tokens)
    : tokens(tokens), pos(0)
{
    buildTable();
}

Token Parser::lookahead() const {
    return tokens[pos];
}

void Parser::advance() {
    ++pos;
}

bool Parser::isOp(TokenType t) const {
    return t == TokenType::PLUS
        || t == TokenType::MINUS
        || t == TokenType::MULT
        || t == TokenType::EQUALS
        || t == TokenType::CONDITIONAL
        || t == TokenType::LAMBDA
        || t == TokenType::LET;
}

std::string Parser::opName(TokenType t) const {
    switch (t) {
        case TokenType::PLUS:        return "PLUS";
        case TokenType::MULT:        return "MULT";
        case TokenType::EQUALS:      return "EQUALS";
        case TokenType::MINUS:       return "MINUS";
        case TokenType::CONDITIONAL: return "CONDITIONAL";
        case TokenType::LAMBDA:      return "LAMBDA";
        case TokenType::LET:         return "LET";
        default:                     return tokenName(t);
    }
}

std::string Parser::nontermName(NonTerm n) const {
    switch (n) {
        case NonTerm::PROGRAM:    return "<program>";
        case NonTerm::EXPR:       return "<expr>";
        case NonTerm::PAREN_EXPR: return "<paren-expr>";
        case NonTerm::ARGLIST:    return "<arglist>";
    }
    return "<?>";
}

void Parser::buildTable() {
    // <program> -> <expr>
    table[{NonTerm::PROGRAM, TokenType::NUMBER}]     = { N(NonTerm::EXPR) };
    table[{NonTerm::PROGRAM, TokenType::IDENTIFIER}] = { N(NonTerm::EXPR) };
    table[{NonTerm::PROGRAM, TokenType::LPAREN}]     = { N(NonTerm::EXPR) };

    // <expr> -> NUMBER | IDENTIFIER | '(' <paren-expr> ')'
    table[{NonTerm::EXPR, TokenType::NUMBER}]     = { T(TokenType::NUMBER) };
    table[{NonTerm::EXPR, TokenType::IDENTIFIER}] = { T(TokenType::IDENTIFIER) };
    table[{NonTerm::EXPR, TokenType::LPAREN}]     = { T(TokenType::LPAREN), N(NonTerm::PAREN_EXPR), T(TokenType::RPAREN) };

    // operator forms
    table[{NonTerm::PAREN_EXPR, TokenType::PLUS}]        = { T(TokenType::PLUS), N(NonTerm::EXPR), N(NonTerm::EXPR) };
    table[{NonTerm::PAREN_EXPR, TokenType::MULT}]        = { T(TokenType::MULT), N(NonTerm::EXPR), N(NonTerm::EXPR) };
    table[{NonTerm::PAREN_EXPR, TokenType::EQUALS}]      = { T(TokenType::EQUALS), N(NonTerm::EXPR), N(NonTerm::EXPR) };
    table[{NonTerm::PAREN_EXPR, TokenType::MINUS}]       = { T(TokenType::MINUS), N(NonTerm::EXPR), N(NonTerm::EXPR) };
    table[{NonTerm::PAREN_EXPR, TokenType::CONDITIONAL}] = { T(TokenType::CONDITIONAL), N(NonTerm::EXPR), N(NonTerm::EXPR), N(NonTerm::EXPR) };
    table[{NonTerm::PAREN_EXPR, TokenType::LAMBDA}]      = { T(TokenType::LAMBDA), T(TokenType::IDENTIFIER), N(NonTerm::EXPR) };
    table[{NonTerm::PAREN_EXPR, TokenType::LET}]         = { T(TokenType::LET), T(TokenType::IDENTIFIER), N(NonTerm::EXPR), N(NonTerm::EXPR) };

    // application
    table[{NonTerm::PAREN_EXPR, TokenType::NUMBER}]     = { N(NonTerm::EXPR), N(NonTerm::ARGLIST) };
    table[{NonTerm::PAREN_EXPR, TokenType::IDENTIFIER}] = { N(NonTerm::EXPR), N(NonTerm::ARGLIST) };
    table[{NonTerm::PAREN_EXPR, TokenType::LPAREN}]     = { N(NonTerm::EXPR), N(NonTerm::ARGLIST) };

    // arglist
    table[{NonTerm::ARGLIST, TokenType::NUMBER}]     = { N(NonTerm::EXPR), N(NonTerm::ARGLIST) };
    table[{NonTerm::ARGLIST, TokenType::IDENTIFIER}] = { N(NonTerm::EXPR), N(NonTerm::ARGLIST) };
    table[{NonTerm::ARGLIST, TokenType::LPAREN}]     = { N(NonTerm::EXPR), N(NonTerm::ARGLIST) };
    table[{NonTerm::ARGLIST, TokenType::RPAREN}]     = { /* epsilon */ };
}

void Parser::tryReduce(std::vector<Node> &nodeStack) {
    while (!actionStack.empty()) {
        auto act = actionStack.back();
        std::size_t produced = nodeStack.size() - act.nodeStackSizeBefore;
        if (produced < act.rhsCount) {
            break;
        }

        std::vector<Node> children;
        children.reserve(act.rhsCount);
        for (std::size_t i = 0; i < act.rhsCount; ++i) {
            children.push_back(nodeStack.back());
            nodeStack.pop_back();
        }
        std::reverse(children.begin(), children.end());

        Node result;

        switch (act.lhs) {
            case NonTerm::PROGRAM:
                result = children[0];
                break;

            case NonTerm::EXPR:
                if (act.rhsCount == 1) {
                    result = children[0];
                } else {
                    // '(' <paren-expr> ')'
                    result = children[1];
                }
                break;

            case NonTerm::ARGLIST: {
                if (children.size() == 2) {
                    const Node &first = children[0];
                    const Node &rest  = children[1];
                    std::vector<Node> flat;
                    flat.push_back(first);
                    for (const auto &n : rest.children) {
                        flat.push_back(n);
                    }
                    result = Node::List(flat);
                } else {
                    result = Node::List(children);
                }
                break;
            }

            case NonTerm::PAREN_EXPR: {
                // operator form?
                if (!children.empty() && children[0].isAtom()) {
                    const std::string &head = children[0].a;
                    if (head == "PLUS" || head == "MULT" || head == "EQUALS" ||
                        head == "MINUS" || head == "CONDITIONAL" ||
                        head == "LAMBDA" || head == "LET") {
                        result = Node::List(children);
                        break;
                    }
                }
                // application
                if (children.size() == 2) {
                    const Node &func = children[0];
                    const Node &args = children[1];
                    std::vector<Node> app;
                    app.push_back(func);
                    for (const auto &n : args.children) {
                        app.push_back(n);
                    }
                    result = Node::List(app);
                } else {
                    result = Node::List(children);
                }
                break;
            }
        }

        nodeStack.push_back(result);
        actionStack.pop_back();
    }
}

Node Parser::parse() {
    std::vector<Symbol> stack;
    stack.push_back(T(TokenType::END));
    stack.push_back(N(NonTerm::PROGRAM));

    std::vector<Node> nodeStack;

    while (!stack.empty()) {
        Symbol top = stack.back();
        Token  la  = lookahead();

        if (top.kind == SymbolType::TERMINAL) {
            if (top.term != la.type) {
                throw std::runtime_error(
                    "Syntax error: expected " + tokenName(top.term) +
                    " but found " + tokenName(la.type)
                );
            }

            if (la.type != TokenType::END) {
                Node termNode;
                if (la.type == TokenType::NUMBER) {
                    termNode = Node::Atom(la.lexeme);
                } else if (la.type == TokenType::IDENTIFIER) {
                    termNode = Node::Atom(la.lexeme);
                } else if (isOp(la.type)) {
                    termNode = Node::Atom(opName(la.type));
                } else {
                    termNode = Node::List({});
                }
                nodeStack.push_back(termNode);
            }

            stack.pop_back();
            advance();
        } else {
            TableKey key{top.nonterm, la.type};
            auto it = table.find(key);
            if (it == table.end()) {
                throw std::runtime_error(
                    "Syntax error: unexpected token " + tokenName(la.type) +
                    " while parsing " + nontermName(top.nonterm)
                );
            }
            const auto &prod = it->second;
            stack.pop_back();

            if (prod.empty()) {
                nodeStack.push_back(Node::List({}));
            } else {
                for (auto rit = prod.rbegin(); rit != prod.rend(); ++rit) {
                    stack.push_back(*rit);
                }
                actionStack.push_back(
                    PendingAction{top.nonterm, nodeStack.size(), prod.size()}
                );
            }
        }

        tryReduce(nodeStack);
    }

    if (pos != tokens.size()) {
        throw std::runtime_error("Syntax error: extra input after expression");
    }
    if (nodeStack.size() != 1) {
        throw std::runtime_error("Internal parse error: node stack not singular");
    }
    return nodeStack.back();
}
