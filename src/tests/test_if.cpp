#include <cstdio>
#include <fstream>
#include <print>
#include <sstream>

#include "test_ressource.hpp"

void test_if() {
  std::string file = "if.spy";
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
  v_test.emplace_back(IDENT, "a", Position{0, 0});
  v_test.emplace_back(NEWLINE, "", Position{0, 0});
  v_test.emplace_back(IDENT, "c", Position{0, 0});
  v_test.emplace_back(ASSIGN, "=", Position{0, 0});
  v_test.emplace_back(INT, "1", Position{0, 0});
  v_test.emplace_back(NEWLINE, "", Position{0, 0});
  v_test.emplace_back(IF, "", Position{0, 0});
  v_test.emplace_back(IDENT, "a", Position{0, 0});
  v_test.emplace_back(COMP, "==", Position{0, 0});
  v_test.emplace_back(INT, "0", Position{0, 0});
  v_test.emplace_back(COLON, "", Position{0, 0});
  v_test.emplace_back(NEWLINE, "", Position{0, 0});
  v_test.emplace_back(BEGIN, "", Position{0, 0});
  v_test.emplace_back(IDENT, "d", Position{0, 0});
  v_test.emplace_back(ASSIGN, "=", Position{0, 0});
  v_test.emplace_back(INT, "3", Position{0, 0});
  v_test.emplace_back(NEWLINE, "", Position{0, 0});
  v_test.emplace_back(NEWLINE, "", Position{0, 0});
  v_test.emplace_back(END, "", Position{0, 0});
  v_test.emplace_back(ELSE, "", Position{0, 0});
  v_test.emplace_back(COLON, "", Position{0, 0});
  v_test.emplace_back(NEWLINE, "", Position{0, 0});
  v_test.emplace_back(BEGIN, "", Position{0, 0});
  v_test.emplace_back(IDENT, "d", Position{0, 0});
  v_test.emplace_back(ASSIGN, "=", Position{0, 0});
  v_test.emplace_back(INT, "4", Position{0, 0});
  v_test.emplace_back(NEWLINE, "", Position{0, 0});
  v_test.emplace_back(NEWLINE, "", Position{0, 0});
  v_test.emplace_back(NEWLINE, "", Position{0, 0});
  v_test.emplace_back(END, "", Position{0, 0});
  v_test.emplace_back(IF, "", Position{0, 0});
  v_test.emplace_back(IDENT, "a", Position{0, 0});
  v_test.emplace_back(COMP, "==", Position{0, 0});
  v_test.emplace_back(IDENT, "c", Position{0, 0});
  v_test.emplace_back(COLON, "", Position{0, 0});
  v_test.emplace_back(NEWLINE, "", Position{0, 0});
  v_test.emplace_back(BEGIN, "", Position{0, 0});
  v_test.emplace_back(IDENT, "d", Position{0, 0});
  v_test.emplace_back(ASSIGN, "=", Position{0, 0});
  v_test.emplace_back(INT, "5", Position{0, 0});
  v_test.emplace_back(NEWLINE, "", Position{0, 0});
  v_test.emplace_back(NEWLINE, "", Position{0, 0});
  v_test.emplace_back(END, "", Position{0, 0});
  v_test.emplace_back(ELSE, "", Position{0, 0});
  v_test.emplace_back(COLON, "", Position{0, 0});
  v_test.emplace_back(NEWLINE, "", Position{0, 0});
  v_test.emplace_back(BEGIN, "", Position{0, 0});
  v_test.emplace_back(IDENT, "d", Position{0, 0});
  v_test.emplace_back(ASSIGN, "=", Position{0, 0});
  v_test.emplace_back(INT, "6", Position{0, 0});
  v_test.emplace_back(NEWLINE, "", Position{0, 0});
  v_test.emplace_back(NEWLINE, "", Position{0, 0});
  v_test.emplace_back(END, "", Position{0, 0});
  test_ending(file, v_test, lexemes);
}
