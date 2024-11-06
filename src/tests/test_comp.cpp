#include <cstdio>
#include <fstream>
#include <print>
#include <sstream>

#include "test_ressource.hpp"

void test_comp() {
  std::string file = "comp.spy";
  std::ifstream t("tests/spy_base_tests/" + file);
  std::stringstream buffer;
  buffer << t.rdbuf();
  std::string source = buffer.str();
  std::vector<Lexeme> lexemes = generate_lexemes(source);
  std::vector<Lexeme> v_test;

  v_test.emplace_back(LPAREN, "");
  v_test.emplace_back(IDENT, "a");
  v_test.emplace_back(COMP, "<");
  v_test.emplace_back(IDENT, "b");
  v_test.emplace_back(RPAREN, "");
  v_test.emplace_back(OR, "");
  v_test.emplace_back(LPAREN, "");
  v_test.emplace_back(IDENT, "b");
  v_test.emplace_back(COMP, ">=");
  v_test.emplace_back(IDENT, "z");
  v_test.emplace_back(RPAREN, "");
  v_test.emplace_back(AND, "");
  v_test.emplace_back(IDENT, "and_");
  v_test.emplace_back(COMP, "!=");
  v_test.emplace_back(INT, "7");
  v_test.emplace_back(OR, "");
  v_test.emplace_back(IDENT, "z");
  v_test.emplace_back(COMP, "<=");
  v_test.emplace_back(IDENT, "k");
  v_test.emplace_back(AND, "");
  v_test.emplace_back(IDENT, "g");
  v_test.emplace_back(COMP, ">");
  v_test.emplace_back(IDENT, "o");
  test_ending(file, v_test, lexemes);
}
