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
  v_test.emplace_back(DEF, "", Position{0, 0});
  v_test.emplace_back(IDENT, "foo", Position{0, 0});
  v_test.emplace_back(LPAREN, "", Position{0, 0});
  v_test.emplace_back(IDENT, "i", Position{0, 0});
  v_test.emplace_back(COMMA, "", Position{0, 0});
  v_test.emplace_back(IDENT, "ne", Position{0, 0});
  v_test.emplace_back(COMMA, "", Position{0, 0});
  v_test.emplace_back(IDENT, "ko", Position{0, 0});
  v_test.emplace_back(RPAREN, "", Position{0, 0});
  v_test.emplace_back(COLON, "", Position{0, 0});
  v_test.emplace_back(NEWLINE, "", Position{0, 0});
  v_test.emplace_back(BEGIN, "", Position{0, 0});
  v_test.emplace_back(IDENT, "s", Position{0, 0});
  v_test.emplace_back(ASSIGN, "=", Position{0, 0});
  v_test.emplace_back(INT, "5", Position{0, 0});
  v_test.emplace_back(NEWLINE, "", Position{0, 0});
  v_test.emplace_back(IDENT, "uwu", Position{0, 0});
  v_test.emplace_back(ASSIGN, "=", Position{0, 0});
  v_test.emplace_back(IDENT, "ne", Position{0, 0});
  v_test.emplace_back(PLUS, "", Position{0, 0});
  v_test.emplace_back(STR, "  j  ", Position{0, 0});
  v_test.emplace_back(NEWLINE, "", Position{0, 0});
  v_test.emplace_back(NEWLINE, "", Position{0, 0});
  v_test.emplace_back(NEWLINE, "", Position{0, 0});
  v_test.emplace_back(NEWLINE, "", Position{0, 0});
  v_test.emplace_back(RETURN, "", Position{0, 0});
  v_test.emplace_back(IDENT, "uwu", Position{0, 0});
  v_test.emplace_back(PLUS, "", Position{0, 0});
  v_test.emplace_back(IDENT, "ko", Position{0, 0});
  v_test.emplace_back(NEWLINE, "", Position{0, 0});
  v_test.emplace_back(END, "", Position{0, 0});
  test_ending(file, v_test, lexemes);
}
