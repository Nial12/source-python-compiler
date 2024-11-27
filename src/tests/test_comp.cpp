#include <cstdio>
#include <fstream>
#include <print>
#include <sstream>

#include "test_ressource.hpp"

void test_comp() {
  std::string file = "comp.spy";
  std::ifstream t("tests/spy_base_tests/" + file);
  std::stringstream buffer;
  buffer << t.rdbuf();
  std::string source = buffer.str();
  std::vector<Lexeme> lexemes = generate_lexemes(source);
  std::vector<Lexeme> v_test;

  v_test.emplace_back(LPAREN, "", Position{0, 0});
  v_test.emplace_back(IDENT, "a", Position{0, 0});
  v_test.emplace_back(COMP, "<", Position{0, 0});
  v_test.emplace_back(IDENT, "b", Position{0, 0});
  v_test.emplace_back(RPAREN, "", Position{0, 0});
  v_test.emplace_back(OR, "", Position{0, 0});
  v_test.emplace_back(LPAREN, "", Position{0, 0});
  v_test.emplace_back(IDENT, "b", Position{0, 0});
  v_test.emplace_back(COMP, ">=", Position{0, 0});
  v_test.emplace_back(IDENT, "z", Position{0, 0});
  v_test.emplace_back(RPAREN, "", Position{0, 0});
  v_test.emplace_back(AND, "", Position{0, 0});
  v_test.emplace_back(IDENT, "and_", Position{0, 0});
  v_test.emplace_back(COMP, "!=", Position{0, 0});
  v_test.emplace_back(INT, "7", Position{0, 0});
  v_test.emplace_back(OR, "", Position{0, 0});
  v_test.emplace_back(IDENT, "z", Position{0, 0});
  v_test.emplace_back(COMP, "<=", Position{0, 0});
  v_test.emplace_back(IDENT, "k", Position{0, 0});
  v_test.emplace_back(AND, "", Position{0, 0});
  v_test.emplace_back(IDENT, "g", Position{0, 0});
  v_test.emplace_back(COMP, ">", Position{0, 0});
  v_test.emplace_back(IDENT, "o", Position{0, 0});
  test_ending(file, v_test, lexemes);
}
