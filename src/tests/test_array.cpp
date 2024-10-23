#include <cstdio>
#include <fstream>
#include <print>
#include <sstream>

#include "test_ressource.hpp"

void test_array() {
  std::string file = "blocks.spy";
  std::ifstream t("tests/spy_base_tests/" + file);
  std::stringstream buffer;
  buffer << t.rdbuf();
  std::string source = buffer.str();
  std::vector<Lexeme> lexemes = generate_lexemes(source);
  std::vector<Lexeme> v_test;
  v_test.reserve(10);
  v_test.emplace_back(IDENT, "a");
  v_test.emplace_back(ASSIGN, "=");
  v_test.emplace_back(LBRACK, "");
  v_test.emplace_back(INT, "1");
  v_test.emplace_back(COMMA, "");
  v_test.emplace_back(INT, "23");
  v_test.emplace_back(COMMA, "");
  v_test.emplace_back(INT, "4");
  v_test.emplace_back(COMMA, "");
  v_test.emplace_back(INT, "5");
  v_test.emplace_back(COMMA, "");
  v_test.emplace_back(INT, "8");
  v_test.emplace_back(RBRACK, "");
  v_test.emplace_back(NEWLINE, "");
  v_test.emplace_back(IDENT, "b");
  v_test.emplace_back(ASSIGN, "=");
  v_test.emplace_back(LBRACK, "");
  v_test.emplace_back(RBRACK, "");
  v_test.emplace_back(NEWLINE, "");
  test_ending(file, v_test, lexemes);
}
