#include <cstdio>
#include <fstream>
#include <print>
#include <sstream>

#include "test_ressource.hpp"

bool test_keyword() {
  std::string file = "keyword.spy";
  std::ifstream t("tests/spy_base_tests/" + file);
  std::stringstream buffer;
  buffer << t.rdbuf();
  std::string source = buffer.str();
  std::vector<Lexeme> lexemes = generate_lexemes(source);
  std::vector<Lexeme> expected;
  expected.emplace_back(IDENT, "a");
  expected.emplace_back(ASSIGN, "=");
  expected.emplace_back(TRUE, "");
  expected.emplace_back(COMP, "!=");
  expected.emplace_back(FALSE, "");
  expected.emplace_back(NEWLINE, "");
  expected.emplace_back(IDENT, "b");
  expected.emplace_back(ASSIGN, "=");
  expected.emplace_back(NONE, "");
  std::vector<std::pair<Lexeme, Lexeme>> out;
  return lexeme_vec_compare(lexemes, expected, out);
}
