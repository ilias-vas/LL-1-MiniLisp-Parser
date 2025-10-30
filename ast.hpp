#ifndef AST_HPP
#define AST_HPP

#include <string>
#include <vector>
#include <ostream>

// very simple tree: either atom or list
struct Node {
    bool atom;
    std::string a;
    std::vector<Node> children;

    static Node Atom(const std::string &s) {
        Node n;
        n.atom = true;
        n.a = s;
        return n;
    }

    static Node List(const std::vector<Node> &chs) {
        Node n;
        n.atom = false;
        n.children = chs;
        return n;
    }

    bool isAtom() const { return atom; }
};

// to JSON
inline void nodeToJson(const Node &n, std::ostream &os) {
    if (n.isAtom()) {
        // decide if this atom is numeric
        bool isNum = !n.a.empty();
        for (char c : n.a) {
            if (c < '0' || c > '9') { isNum = false; break; }
        }
        if (isNum) {
            os << n.a;
        } else {
            os << "\"" << n.a << "\"";
        }
    } else {
        os << "[";
        for (std::size_t i = 0; i < n.children.size(); ++i) {
            nodeToJson(n.children[i], os);
            if (i + 1 < n.children.size()) os << ", ";
        }
        os << "]";
    }
}

#endif
