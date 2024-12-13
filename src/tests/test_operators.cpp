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
  v_test.emplace_back(IDENT, "a", Position{0, 0});
  v_test.emplace_back(ASSIGN, "=", Position{0, 0});
  v_test.emplace_back(INT, "0", Position{0, 0});
  v_test.emplace_back(NEWLINE, "", Position{0, 0});
  v_test.emplace_back(IDENT, "b", Position{0, 0});
  v_test.emplace_back(ASSIGN, "=", Position{0, 0});
  v_test.emplace_back(INT, "1", Position{0, 0});
  v_test.emplace_back(NEWLINE, "", Position{0, 0});
  v_test.emplace_back(IDENT, "c", Position{0, 0});
  v_test.emplace_back(ASSIGN, "=", Position{0, 0});
  v_test.emplace_back(INT, "5", Position{0, 0});
  v_test.emplace_back(NEWLINE, "", Position{0, 0});
  v_test.emplace_back(PRINT, "", Position{0, 0});
  v_test.emplace_back(LPAREN, "", Position{0, 0});
  v_test.emplace_back(IDENT, "a", Position{0, 0});
  v_test.emplace_back(STAR, "", Position{0, 0});
  v_test.emplace_back(IDENT, "b", Position{0, 0});
  v_test.emplace_back(RPAREN, "", Position{0, 0});
  v_test.emplace_back(PLUS, "", Position{0, 0});
  v_test.emplace_back(LPAREN, "", Position{0, 0});
  v_test.emplace_back(INT, "4", Position{0, 0});
  v_test.emplace_back(DIV, "", Position{0, 0});
  v_test.emplace_back(IDENT, "c", Position{0, 0});
  v_test.emplace_back(RPAREN, "", Position{0, 0});
  v_test.emplace_back(NEWLINE, "", Position{0, 0});
  test_ending(file, v_test, lexemes);
}
