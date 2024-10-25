#include <cstdio>
#include <fstream>
#include <print>
#include <sstream>

#include "test_ressource.hpp"

bool test_func() {
  std::string file = "func.spy";
  std::ifstream t("tests/spy_base_tests/" + file);
  std::stringstream buffer;
  buffer << t.rdbuf();
  std::string source = buffer.str();
  std::vector<Lexeme> lexemes = generate_lexemes(source);
  std::vector<Lexeme> expected;
  expected.emplace_back(DEF, "");
  expected.emplace_back(IDENT, "foo");
  expected.emplace_back(LPAREN, "");
  expected.emplace_back(IDENT, "i");
  expected.emplace_back(COMMA, "");
  expected.emplace_back(IDENT, "ne");
  expected.emplace_back(COMMA, "");
  expected.emplace_back(IDENT, "ko");
  expected.emplace_back(RPAREN, "");
  expected.emplace_back(COLON, "");
  expected.emplace_back(NEWLINE, "");
  expected.emplace_back(BEGIN, "");
  expected.emplace_back(IDENT, "s");
  expected.emplace_back(ASSIGN, "=");
  expected.emplace_back(INT, "5");
  expected.emplace_back(NEWLINE, "");
  expected.emplace_back(IDENT, "uwu");
  expected.emplace_back(ASSIGN, "=");
  expected.emplace_back(IDENT, "ne");
  expected.emplace_back(PLUS, "");
  expected.emplace_back(STR, "  j  ");
  expected.emplace_back(NEWLINE, "");
  expected.emplace_back(RETURN, "");
  expected.emplace_back(IDENT, "uwu");
  expected.emplace_back(PLUS, "");
  expected.emplace_back(IDENT, "ko");
  expected.emplace_back(END, "");
  std::vector<std::pair<Lexeme, Lexeme>> out;
  return lexeme_vec_compare(lexemes, expected, out);
}
