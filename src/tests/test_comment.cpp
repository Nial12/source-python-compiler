#include <cstdio>
#include <fstream>
#include <print>
#include <sstream>

#include "test_ressource.hpp"

bool test_comment() {
  std::string file = "comment.spy";
  std::ifstream t("tests/spy_base_tests/" + file);
  std::stringstream buffer;
  buffer << t.rdbuf();
  std::string source = buffer.str();
  std::vector<Lexeme> lexemes = generate_lexemes(source);
  std::vector<Lexeme> expected;

  expected.emplace_back(NEWLINE,"");
  expected.emplace_back(NEWLINE,"");
  expected.emplace_back(NEWLINE,"");
  expected.emplace_back(STR,"nya # uwu ");
  std::vector<std::pair<Lexeme, Lexeme>> out;
  return lexeme_vec_compare(lexemes, expected, out);
}