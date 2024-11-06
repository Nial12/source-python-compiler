#include <cstdio>
#include <fstream>
#include <print>
#include <sstream>

#include "test_ressource.hpp"

void test_for() {
  std::string file = "for.spy";
  std::ifstream t("tests/spy_base_tests/" + file);
  std::stringstream buffer;
  buffer << t.rdbuf();
  std::string source = buffer.str();
  std::vector<Lexeme> lexemes = generate_lexemes(source);
  std::vector<Lexeme> v_test;
  v_test.emplace_back(FOR, "");
  v_test.emplace_back(IDENT, "i");
  v_test.emplace_back(IN, "");
  v_test.emplace_back(LBRACK, "");
  v_test.emplace_back(INT, "0");
  v_test.emplace_back(COMMA, "");
  v_test.emplace_back(INT, "1");
  v_test.emplace_back(COMMA, "");
  v_test.emplace_back(INT, "2");
  v_test.emplace_back(RBRACK, "");
  v_test.emplace_back(COLON, "");
  v_test.emplace_back(NEWLINE, "");
  v_test.emplace_back(BEGIN, "");
  v_test.emplace_back(PRINT, "");
  v_test.emplace_back(IDENT, "i");
  v_test.emplace_back(NEWLINE, "");
  v_test.emplace_back(END, "");
  test_ending(file, v_test, lexemes);
}
