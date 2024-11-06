#include <cstdio>
#include <fstream>
#include <print>
#include <sstream>

#include "test_ressource.hpp"

void test_func() {
  std::string file = "func.spy";
  std::ifstream t("tests/spy_base_tests/" + file);
  std::stringstream buffer;
  buffer << t.rdbuf();
  std::string source = buffer.str();
  std::vector<Lexeme> lexemes = generate_lexemes(source);
  std::vector<Lexeme> v_test;
  v_test.emplace_back(DEF, "");
  v_test.emplace_back(IDENT, "foo");
  v_test.emplace_back(LPAREN, "");
  v_test.emplace_back(IDENT, "i");
  v_test.emplace_back(COMMA, "");
  v_test.emplace_back(IDENT, "ne");
  v_test.emplace_back(COMMA, "");
  v_test.emplace_back(IDENT, "ko");
  v_test.emplace_back(RPAREN, "");
  v_test.emplace_back(COLON, "");
  v_test.emplace_back(NEWLINE, "");
  v_test.emplace_back(BEGIN, "");
  v_test.emplace_back(IDENT, "s");
  v_test.emplace_back(ASSIGN, "=");
  v_test.emplace_back(INT, "5");
  v_test.emplace_back(NEWLINE, "");
  v_test.emplace_back(IDENT, "uwu");
  v_test.emplace_back(ASSIGN, "=");
  v_test.emplace_back(IDENT, "ne");
  v_test.emplace_back(PLUS, "");
  v_test.emplace_back(STR, "  j  ");
  v_test.emplace_back(NEWLINE, "");
  v_test.emplace_back(NEWLINE, "");
  v_test.emplace_back(NEWLINE, "");
  v_test.emplace_back(NEWLINE, "");
  v_test.emplace_back(RETURN, "");
  v_test.emplace_back(IDENT, "uwu");
  v_test.emplace_back(PLUS, "");
  v_test.emplace_back(IDENT, "ko");
  v_test.emplace_back(END, "");
  test_ending(file, v_test, lexemes);
}
