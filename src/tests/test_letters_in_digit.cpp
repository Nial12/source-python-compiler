#include <cstdio>
#include <fstream>
#include <print>
#include <sstream>

#include "test_ressource.hpp"

bool test_letters_in_digit() {
  std::string file = "letters_in_digit.spy";
  std::ifstream t("tests/spy_base_tests/" + file);
  std::stringstream buffer;
  buffer << t.rdbuf();
  std::string source = buffer.str();
  std::vector<Lexeme> lexemes = generate_lexemes(source);
  std::vector<Lexeme> expected;

  expected.emplace_back(IDENT,"a");
  expected.emplace_back(ASSIGN,"=");
  expected.emplace_back(ERROR,"(0:4): IDs cannot start with digits");
  expected.emplace_back(NEWLINE,"");
  std::vector<std::pair<Lexeme, Lexeme>> out;
  return lexeme_vec_compare(lexemes, expected, out);
}