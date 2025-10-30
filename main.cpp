#include <iostream>
#include <sstream>
#include <string>
#include "lexer.hpp"
#include "parser.hpp"
#include "ast.hpp"

static std::string normalise_error(const std::string &raw) {
    if (raw.find("expected ) but found $") != std::string::npos ||
        raw.find("unexpected token $ while parsing <paren-expr>") != std::string::npos ||
        raw.find("unexpected token $ while parsing <expr>") != std::string::npos) {
        return "missing closing paren";
    }

    if (raw.find("unexpected token ) while parsing <program>") != std::string::npos ||
        raw.find("unexpected token ) while parsing <expr>") != std::string::npos) {
        return "unmatched paren";
    }

    if (raw.find("expected ) but found NUMBER") != std::string::npos ||
        raw.find("expected ) but found IDENTIFIER") != std::string::npos ||
        raw.find("expected ) but found (") != std::string::npos) {
        return "wrong number of arguments";
    }

    // fallback
    return raw;
}

int main() {
    try {
        std::string line;
        if (!std::getline(std::cin, line)) {
            return 0;
        }

        Lexer lx(line);
        auto toks = lx.tokenize();

        Parser p(toks);
        Node root = p.parse();

        nodeToJson(root, std::cout);
        std::cout << "\n";
    } catch (const std::exception &ex) {
        std::cerr << "ERROR: " << normalise_error(ex.what()) << "\n";
        return 1;
    }
    return 0;
}
