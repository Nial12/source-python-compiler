#include <cstdio>
#include <fstream>
#include <print>
#include <sstream>

#include "test_ressource.hpp"

void test_keyword() {
  std::string file = "keyword.spy";
  std::ifstream t("tests/spy_base_tests/" + file);
  std::stringstream buffer;
  buffer << t.rdbuf();
  std::string source = buffer.str();
  std::vector<Lexeme> lexemes = generate_lexemes(source);
  std::vector<Lexeme> v_test;
  v_test.emplace_back(IDENT, "a");
  v_test.emplace_back(ASSIGN, "=");
  v_test.emplace_back(TRUE, "");
  v_test.emplace_back(COMP, "!=");
  v_test.emplace_back(FALSE, "");
  v_test.emplace_back(NEWLINE, "");
  v_test.emplace_back(IDENT, "b");
  v_test.emplace_back(ASSIGN, "=");
  v_test.emplace_back(NONE, "");
  test_ending(file, v_test, lexemes);
}
