#include <cstdio>
#include <fstream>
#include <print>
#include <sstream>

#include "test_ressource.hpp"

void test_strings() {
  std::string file = "strings.spy";
  std::ifstream t("tests/spy_base_tests/" + file);
  std::stringstream buffer;
  buffer << t.rdbuf();
  std::string source = buffer.str();
  std::vector<Lexeme> lexemes = generate_lexemes(source);
  std::vector<Lexeme> v_test;
  v_test.emplace_back(IDENT, "a");
  v_test.emplace_back(ASSIGN, "=");
  v_test.emplace_back(STR, "\"UwU");
  v_test.emplace_back(NEWLINE, "");
  v_test.emplace_back(IDENT, "b");
  v_test.emplace_back(ASSIGN, "=");
  v_test.emplace_back(STR, " :3\n");
  v_test.emplace_back(NEWLINE, "");
  v_test.emplace_back(IDENT, "a");
  v_test.emplace_back(PLUS, "");
  v_test.emplace_back(IDENT, "b");
  v_test.emplace_back(NEWLINE, "");
  v_test.emplace_back(STR, "ezdzed\n\ned");
  test_ending(file, v_test, lexemes);
}
