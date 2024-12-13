#include <cstdio>
#include <fstream>
#include <print>
#include <sstream>

#include "test_ressource.hpp"

void test_array() {
  std::string file = "array.spy";
  std::ifstream t("tests/spy_base_tests/" + file);
  std::stringstream buffer;
  buffer << t.rdbuf();
  std::string source = buffer.str();
  std::vector<Lexeme> lexemes = generate_lexemes(source);
  std::vector<Lexeme> v_test;
  v_test.reserve(10);
  v_test.emplace_back(IDENT, "a", Position{0, 0});
  v_test.emplace_back(ASSIGN, "=", Position{0, 0});
  v_test.emplace_back(LBRACK, "", Position{0, 0});
  v_test.emplace_back(INT, "1", Position{0, 0});
  v_test.emplace_back(COMMA, "", Position{0, 0});
  v_test.emplace_back(INT, "23", Position{0, 0});
  v_test.emplace_back(COMMA, "", Position{0, 0});
  v_test.emplace_back(INT, "4", Position{0, 0});
  v_test.emplace_back(COMMA, "", Position{0, 0});
  v_test.emplace_back(INT, "5", Position{0, 0});
  v_test.emplace_back(COMMA, "", Position{0, 0});
  v_test.emplace_back(INT, "8", Position{0, 0});
  v_test.emplace_back(RBRACK, "", Position{0, 0});
  v_test.emplace_back(NEWLINE, "", Position{0, 0});
  v_test.emplace_back(IDENT, "b", Position{0, 0});
  v_test.emplace_back(ASSIGN, "=", Position{0, 0});
  v_test.emplace_back(LBRACK, "", Position{0, 0});
  v_test.emplace_back(RBRACK, "", Position{0, 0});
  v_test.emplace_back(NEWLINE, "", Position{0, 0});
  test_ending(file, v_test, lexemes);
}
