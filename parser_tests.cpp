#include <gtest/gtest.h>
#include <sstream>
#include "lexer.hpp"
#include "parser.hpp"
#include "ast.hpp"

static std::string parseToJson(const std::string &src) {
    Lexer lx(src);
    auto toks = lx.tokenize();
    Parser p(toks);
    Node n = p.parse();
    std::ostringstream oss;
    nodeToJson(n, oss);
    return oss.str();
}

TEST(ParserBasic, NumberLiteral) {
    EXPECT_EQ(parseToJson("42"), "42");
}

TEST(ParserBasic, Identifier) {
    EXPECT_EQ(parseToJson("x"), "\"x\"");
}

TEST(ParserBasic, PlusTwoThree) {
    EXPECT_EQ(parseToJson("(+ 2 3)"), "[\"PLUS\", 2, 3]");
}

TEST(ParserBasic, MultX5) {
    EXPECT_EQ(parseToJson("(× x 5)"), "[\"MULT\", \"x\", 5]");
}

TEST(ParserNested, PlusTimes2_3_Then4) {
    EXPECT_EQ(parseToJson("(+ (× 2 3) 4)"),
              "[\"PLUS\", [\"MULT\", 2, 3], 4]");
}

TEST(ParserNested, ConditionalEquals) {
    EXPECT_EQ(parseToJson("(? (= x 0) 1 0)"),
              "[\"CONDITIONAL\", [\"EQUALS\", \"x\", 0], 1, 0]");
}

TEST(ParserFunc, LambdaIdentity) {
    EXPECT_EQ(parseToJson("(λ x x)"),
              "[\"LAMBDA\", \"x\", \"x\"]");
}

TEST(ParserFunc, LetBinding) {
    EXPECT_EQ(parseToJson("(≜ y 10 y)"),
              "[\"LET\", \"y\", 10, \"y\"]");
}

TEST(ParserFunc, ApplicationOfLambda) {
    EXPECT_EQ(parseToJson("((λ x (+ x 1)) 5)"),
              "[[\"LAMBDA\", \"x\", [\"PLUS\", \"x\", 1]], 5]");
}

TEST(ParserErrors, MissingClosingParen) {
    EXPECT_THROW(parseToJson("(+ 2"), std::runtime_error);
}
TEST(ParserErrors, UnmatchedParen) {
    EXPECT_THROW(parseToJson(")"), std::runtime_error);
}
TEST(ParserErrors, TooManyArgsToPlus) {
    EXPECT_THROW(parseToJson("(+ 2 3 4)"), std::runtime_error);
}
TEST(ParserErrors, LambdaMissingId) {
    EXPECT_THROW(parseToJson("(λ)"), std::runtime_error);
}
TEST(ParserErrors, LambdaMissingBody) {
    EXPECT_THROW(parseToJson("(λ x)"), std::runtime_error);
}
