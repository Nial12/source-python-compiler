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
  v_test.emplace_back(IDENT, "a");
  v_test.emplace_back(ASSIGN, "=");
  v_test.emplace_back(INT, "0");
  v_test.emplace_back(NEWLINE, "");
  v_test.emplace_back(IDENT, "b");
  v_test.emplace_back(ASSIGN, "=");
  v_test.emplace_back(IDENT, "a");
  v_test.emplace_back(NEWLINE, "");
  v_test.emplace_back(IDENT, "c");
  v_test.emplace_back(ASSIGN, "=");
  v_test.emplace_back(INT, "1");
  v_test.emplace_back(NEWLINE, "");
  v_test.emplace_back(IF, "");
  v_test.emplace_back(IDENT, "a");
  v_test.emplace_back(COMP, "==");
  v_test.emplace_back(INT, "0");
  v_test.emplace_back(COLON, "");
  v_test.emplace_back(NEWLINE, "");
  v_test.emplace_back(BEGIN, "");
  v_test.emplace_back(BEGIN, "");
  v_test.emplace_back(BEGIN, "");
  v_test.emplace_back(BEGIN, "");
  v_test.emplace_back(IDENT, "d");
  v_test.emplace_back(ASSIGN, "=");
  v_test.emplace_back(INT, "3");
  v_test.emplace_back(NEWLINE, "");
  v_test.emplace_back(END, "");
  v_test.emplace_back(END, "");
  v_test.emplace_back(END, "");
  v_test.emplace_back(END, "");
  v_test.emplace_back(ELSE, "");
  v_test.emplace_back(COLON, "");
  v_test.emplace_back(NEWLINE, "");
  v_test.emplace_back(BEGIN, "");
  v_test.emplace_back(BEGIN, "");
  v_test.emplace_back(BEGIN, "");
  v_test.emplace_back(BEGIN, "");
  v_test.emplace_back(IDENT, "d");
  v_test.emplace_back(ASSIGN, "=");
  v_test.emplace_back(INT, "4");
  v_test.emplace_back(NEWLINE, "");
  v_test.emplace_back(END, "");
  v_test.emplace_back(END, "");
  v_test.emplace_back(END, "");
  v_test.emplace_back(END, "");
  v_test.emplace_back(NEWLINE, "");
  v_test.emplace_back(IF, "");
  v_test.emplace_back(IDENT, "a");
  v_test.emplace_back(COMP, "==");
  v_test.emplace_back(IDENT, "c");
  v_test.emplace_back(COLON, "");
  v_test.emplace_back(NEWLINE, "");
  v_test.emplace_back(BEGIN, "");
  v_test.emplace_back(BEGIN, "");
  v_test.emplace_back(BEGIN, "");
  v_test.emplace_back(BEGIN, "");
  v_test.emplace_back(IDENT, "d");
  v_test.emplace_back(ASSIGN, "=");
  v_test.emplace_back(INT, "5");
  v_test.emplace_back(NEWLINE, "");
  v_test.emplace_back(END, "");
  v_test.emplace_back(END, "");
  v_test.emplace_back(END, "");
  v_test.emplace_back(END, "");
  v_test.emplace_back(ELSE, "");
  v_test.emplace_back(COLON, "");
  v_test.emplace_back(NEWLINE, "");
  v_test.emplace_back(BEGIN, "");
  v_test.emplace_back(BEGIN, "");
  v_test.emplace_back(BEGIN, "");
  v_test.emplace_back(BEGIN, "");
  v_test.emplace_back(IDENT, "d");
  v_test.emplace_back(ASSIGN, "=");
  v_test.emplace_back(INT, "6");
  v_test.emplace_back(NEWLINE, "");
  v_test.emplace_back(END, "");
  v_test.emplace_back(END, "");
  v_test.emplace_back(END, "");
  v_test.emplace_back(END, "");
  test_ending(file, v_test, lexemes);
}
