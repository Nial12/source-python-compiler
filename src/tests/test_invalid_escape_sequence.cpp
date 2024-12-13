#include <cstdio>
#include <fstream>
#include <print>
#include <sstream>

#include "test_ressource.hpp"

void test_invalid_escape_sequence() {
  std::string file = "invalid_escape_sequence.spy";
  std::ifstream t("tests/spy_base_tests/" + file);
  std::stringstream buffer;
  buffer << t.rdbuf();
  std::string source = buffer.str();
  std::vector<Lexeme> lexemes = generate_lexemes(source);
  std::vector<Lexeme> v_test;

  v_test.emplace_back(IDENT, "a", Position{0, 0});
  v_test.emplace_back(ASSIGN, "=", Position{0, 0});
  v_test.emplace_back(ERROR, "invalid escape sequence '\\t'", Position{0, 0});
  v_test.emplace_back(STR, "UwUOwO", Position{0, 0});
  v_test.emplace_back(NEWLINE, "", Position{0, 0});
  test_ending(file, v_test, lexemes);
}
