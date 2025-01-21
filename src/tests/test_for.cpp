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
  v_test.emplace_back(FOR, "", Position{0, 0});
  v_test.emplace_back(IDENT, "i", Position{0, 0});
  v_test.emplace_back(IN, "", Position{0, 0});
  v_test.emplace_back(LBRACK, "", Position{0, 0});
  v_test.emplace_back(INT, "0", Position{0, 0});
  v_test.emplace_back(COMMA, "", Position{0, 0});
  v_test.emplace_back(INT, "1", Position{0, 0});
  v_test.emplace_back(COMMA, "", Position{0, 0});
  v_test.emplace_back(INT, "2", Position{0, 0});
  v_test.emplace_back(RBRACK, "", Position{0, 0});
  v_test.emplace_back(COLON, "", Position{0, 0});
  v_test.emplace_back(NEWLINE, "", Position{0, 0});
  v_test.emplace_back(BEGIN, "", Position{0, 0});
  v_test.emplace_back(PRINT, "", Position{0, 0});
  v_test.emplace_back(IDENT, "i", Position{0, 0});
  v_test.emplace_back(NEWLINE, "", Position{0, 0});
  v_test.emplace_back(NEWLINE, "", Position{0, 0});
  v_test.emplace_back(END, "", Position{0, 0});
  test_ending(file, v_test, lexemes);
}
