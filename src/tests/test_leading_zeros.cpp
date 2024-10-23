#include <cstdio>
#include <fstream>
#include <print>
#include <sstream>

#include "test_ressource.hpp"

bool test_leading_zeros() {
  std::string file = "leading_zeros.spy";
  std::ifstream t("tests/spy_base_tests/" + file);
  std::stringstream buffer;
  buffer << t.rdbuf();
  std::string source = buffer.str();
  std::vector<Lexeme> lexemes = generate_lexemes(source);
  std::vector<Lexeme> expected;

  expected.emplace_back(IDENT,"a");
  expected.emplace_back(ASSIGN,"=");
  expected.emplace_back(ERROR,"(0:2): Leading 0s are not allowed");
  expected.emplace_back(INT,"15");
  expected.emplace_back(NEWLINE,"");
  std::vector<std::pair<Lexeme, Lexeme>> out;
  return lexeme_vec_compare(lexemes, expected, out);
}