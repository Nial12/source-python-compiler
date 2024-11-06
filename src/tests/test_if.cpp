#include <cstdio>
#include <fstream>
#include <print>
#include <sstream>

#include "test_ressource.hpp"

bool test_if() {
  std::string file = "if.spy";
  std::ifstream t("tests/spy_base_tests/" + file);
  std::stringstream buffer;
  buffer << t.rdbuf();
  std::string source = buffer.str();
  std::vector<Lexeme> lexemes = generate_lexemes(source);
  std::vector<Lexeme> expected;
  expected.emplace_back(IDENT, "a");
  expected.emplace_back(ASSIGN, "=");
  expected.emplace_back(INT, "0");
  expected.emplace_back(NEWLINE, "");
  expected.emplace_back(IDENT, "b");
  expected.emplace_back(ASSIGN, "=");
  expected.emplace_back(IDENT, "a");
  expected.emplace_back(NEWLINE, "");
  expected.emplace_back(IDENT, "c");
  expected.emplace_back(ASSIGN, "=");
  expected.emplace_back(INT, "1");
  expected.emplace_back(NEWLINE, "");
  expected.emplace_back(IF, "");
  expected.emplace_back(IDENT, "a");
  expected.emplace_back(COMP, "==");
  expected.emplace_back(INT, "0");
  expected.emplace_back(COLON, "");
  expected.emplace_back(NEWLINE, "");
  expected.emplace_back(BEGIN, "");
  expected.emplace_back(BEGIN, "");
  expected.emplace_back(BEGIN, "");
  expected.emplace_back(BEGIN, "");
  expected.emplace_back(IDENT, "d");
  expected.emplace_back(ASSIGN, "=");
  expected.emplace_back(INT, "3");
  expected.emplace_back(NEWLINE, "");
  expected.emplace_back(END, "");
  expected.emplace_back(END, "");
  expected.emplace_back(END, "");
  expected.emplace_back(END, "");
  expected.emplace_back(ELSE, "");
  expected.emplace_back(COLON, "");
  expected.emplace_back(NEWLINE, "");
  expected.emplace_back(BEGIN, "");
  expected.emplace_back(BEGIN, "");
  expected.emplace_back(BEGIN, "");
  expected.emplace_back(BEGIN, "");
  expected.emplace_back(IDENT, "d");
  expected.emplace_back(ASSIGN, "=");
  expected.emplace_back(INT, "4");
  expected.emplace_back(NEWLINE, "");
  expected.emplace_back(END, "");
  expected.emplace_back(END, "");
  expected.emplace_back(END, "");
  expected.emplace_back(END, "");
  expected.emplace_back(NEWLINE, "");
  expected.emplace_back(IF, "");
  expected.emplace_back(IDENT, "a");
  expected.emplace_back(COMP, "==");
  expected.emplace_back(IDENT, "c");
  expected.emplace_back(COLON, "");
  expected.emplace_back(NEWLINE, "");
  expected.emplace_back(BEGIN, "");
  expected.emplace_back(BEGIN, "");
  expected.emplace_back(BEGIN, "");
  expected.emplace_back(BEGIN, "");
  expected.emplace_back(IDENT, "d");
  expected.emplace_back(ASSIGN, "=");
  expected.emplace_back(INT, "5");
  expected.emplace_back(NEWLINE, "");
  expected.emplace_back(END, "");
  expected.emplace_back(END, "");
  expected.emplace_back(END, "");
  expected.emplace_back(END, "");
  expected.emplace_back(ELSE, "");
  expected.emplace_back(COLON, "");
  expected.emplace_back(NEWLINE, "");
  expected.emplace_back(BEGIN, "");
  expected.emplace_back(BEGIN, "");
  expected.emplace_back(BEGIN, "");
  expected.emplace_back(BEGIN, "");
  expected.emplace_back(IDENT, "d");
  expected.emplace_back(ASSIGN, "=");
  expected.emplace_back(INT, "6");
  expected.emplace_back(NEWLINE, "");
  expected.emplace_back(END, "");
  expected.emplace_back(END, "");
  expected.emplace_back(END, "");
  expected.emplace_back(END, "");
  std::vector<std::pair<Lexeme, Lexeme>> out;
  return lexeme_vec_compare(lexemes, expected, out);
}
