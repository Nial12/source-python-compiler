#include <cstdio>
#include <fstream>
#include <print>
#include <sstream>

#include "test_ressource.hpp"

void test_operators() {
  std::string file = "operators.spy";
  std::ifstream t("tests/spy_base_tests/" + file);
  std::stringstream buffer;
  buffer << t.rdbuf();
  std::string source = buffer.str();
  std::vector<Lexeme> lexemes = generate_lexemes(source);
  std::vector<Lexeme> v_test;
  v_test.emplace_back(IDENT, "a");
  v_test.emplace_back(ASSIGN, "=");
  v_test.emplace_back(INT, "0");
  v_test.emplace_back(NEWLINE, "");
  v_test.emplace_back(IDENT, "b");
  v_test.emplace_back(ASSIGN, "=");
  v_test.emplace_back(INT, "1");
  v_test.emplace_back(NEWLINE, "");
  v_test.emplace_back(IDENT, "c");
  v_test.emplace_back(ASSIGN, "=");
  v_test.emplace_back(INT, "5");
  v_test.emplace_back(NEWLINE, "");
  v_test.emplace_back(PRINT, "");
  v_test.emplace_back(LPAREN, "");
  v_test.emplace_back(IDENT, "a");
  v_test.emplace_back(STAR, "");
  v_test.emplace_back(IDENT, "b");
  v_test.emplace_back(RPAREN, "");
  v_test.emplace_back(PLUS, "");
  v_test.emplace_back(LPAREN, "");
  v_test.emplace_back(INT, "4");
  v_test.emplace_back(DIV, "");
  v_test.emplace_back(IDENT, "c");
  v_test.emplace_back(RPAREN, "");
  v_test.emplace_back(NEWLINE, "");
  test_ending(file, v_test, lexemes);
}
