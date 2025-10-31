# MiniLisp LL(1) Parser - 41080 Theory of Computing Science Assignment 2

Small table-driven LL(1) parser for a left-factored MiniLisp grammar. Includes UTF-8 aware lexer, JSON-style parse tree output, and gtest tests.

## Grammar
We parse:

- `<program> ::= <expr>`
- `<expr> ::= NUMBER | IDENTIFIER | '(' <paren-expr> ')'`
- `<paren-expr> ::= '+' <expr> <expr>
  | '×' <expr> <expr>
  | '=' <expr> <expr>
  | '−' <expr> <expr>
  | '?' <expr> <expr> <expr>
  | 'λ' IDENTIFIER <expr>
  | '≜' IDENTIFIER <expr> <expr>
  | <expr> <expr>*`
- `<arglist> ::= <expr> <arglist> | ε`

All operator forms start with a distinct terminal; application starts with FIRST(expr) = {NUMBER, IDENTIFIER, '('}, so the grammar is LL(1).

## Build

```bash
make        # builds ./minilisp
make test   # builds + runs ./minilisp_tests (needs gtest)
make clean
```
To build the project you will need to have GTEST installed locally as well as Clang++ with C++ version 20. The makefile in this repo assumes you are on a Mac that has downloaded GTEST through homebrew. 

Adjust it according to where your installation lives. Alternatively, you could just compile without GTEST and verify the tests manually.

## Run
```
./minilisp
(+ (× 2 3) 4)
["PLUS", ["MULT", 2, 3], 4]
```
