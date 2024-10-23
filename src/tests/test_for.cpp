#include <cstdio>
#include <fstream>
#include <print>
#include <sstream>

#include "test_ressource.hpp"

bool test_for() {
  std::string file = "for.spy";
  std::ifstream t("tests/spy_base_tests/" + file);
  std::stringstream buffer;
  buffer << t.rdbuf();
  std::string source = buffer.str();
  std::vector<Lexeme> lexemes = generate_lexemes(source);
  std::vector<Lexeme> expected;
  expected.emplace_back(FOR, "");
  expected.emplace_back(IDENT, "i");
  expected.emplace_back(IN, "");
  expected.emplace_back(LBRACK, "");
  expected.emplace_back(INT, "0");
  expected.emplace_back(COMMA, "");
  expected.emplace_back(INT, "1");
  expected.emplace_back(COMMA, "");
  expected.emplace_back(INT, "2");
  expected.emplace_back(RBRACK, "");
  expected.emplace_back(COLON, "");
  expected.emplace_back(NEWLINE, "");
  expected.emplace_back(BEGIN, "");
  expected.emplace_back(PRINT, "");
  expected.emplace_back(IDENT, "i");
  expected.emplace_back(NEWLINE, "");
  expected.emplace_back(END, "");
  std::vector<std::pair<Lexeme, Lexeme>> out;
  return lexeme_vec_compare(lexemes, expected, out);
}
