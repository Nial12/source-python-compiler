#include <cstdio>
#include <fstream>
#include <print>
#include <sstream>

#include "test_ressource.hpp"

void test_letters_in_digit() {
  std::string file = "letters_in_digit.spy";
  std::ifstream t("tests/spy_base_tests/" + file);
  std::stringstream buffer;
  buffer << t.rdbuf();
  std::string source = buffer.str();
  std::vector<Lexeme> lexemes = generate_lexemes(source);
  std::vector<Lexeme> v_test;

  v_test.emplace_back(IDENT, "a");
  v_test.emplace_back(ASSIGN, "=");
  v_test.emplace_back(ERROR, "(0:4): IDs cannot start with digits");
  v_test.emplace_back(NEWLINE, "");
  test_ending(file, v_test, lexemes);
}
