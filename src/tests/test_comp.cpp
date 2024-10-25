#include <cstdio>
#include <fstream>
#include <print>
#include <sstream>

#include "test_ressource.hpp"

bool test_comp() {
  std::string file = "comp.spy";
  std::ifstream t("tests/spy_base_tests/" + file);
  std::stringstream buffer;
  buffer << t.rdbuf();
  std::string source = buffer.str();
  std::vector<Lexeme> lexemes = generate_lexemes(source);
  std::vector<Lexeme> expected;

  expected.emplace_back(LPAREN,"");
  expected.emplace_back(IDENT,"a");
  expected.emplace_back(COMP,"<");
  expected.emplace_back(IDENT,"b");
  expected.emplace_back(RPAREN,"");
  expected.emplace_back(OR,"");
  expected.emplace_back(LPAREN,"");
  expected.emplace_back(IDENT,"b");
  expected.emplace_back(COMP,">=");
  expected.emplace_back(IDENT,"z");
  expected.emplace_back(RPAREN,"");
  expected.emplace_back(AND,"");
  expected.emplace_back(IDENT,"and_");
  expected.emplace_back(COMP,"!=");
  expected.emplace_back(INT,"7");
  expected.emplace_back(OR,"");
  expected.emplace_back(IDENT,"z");
  expected.emplace_back(COMP,"<=");
  expected.emplace_back(IDENT,"k");
  expected.emplace_back(AND,"");
  expected.emplace_back(IDENT,"g");
  expected.emplace_back(COMP,">");
  expected.emplace_back(IDENT,"o");
  std::vector<std::pair<Lexeme, Lexeme>> out;
  return lexeme_vec_compare(lexemes, expected, out);
}