#include "lexer/lexer.hpp"
#include "parser/ast.hpp"
#include "parser/parser.hpp"
#include "tests/test_ressource.hpp"
#include <cstdio>
#include <fstream>
#include <print>
#include <sstream>
#include <string>
#include <vector>

void print_help() { printf("uwu\n"); }

int main(int argc, char **argv) {
  std::vector<std::string> arguments(argv + 1, argv + argc);
  std::string source;
  if (arguments.size() >= 1) {
    if (arguments[0] == "-h") {
      print_help();
      return 0;
    }

    if (arguments.size() == 1 &&
        arguments[0][0] !=
            '-') { // Files that will be compiled must not start with a `-`
      std::ifstream t(arguments[0]);
      std::stringstream buffer;
      buffer << t.rdbuf();
      source = buffer.str();
    } else if (arguments.size() == 2 && arguments[0] == "-stdin") {
      source = arguments[1];
    } else if (arguments.size() == 1 && arguments[0] == "-test") {
      test();
    } else {
      print_help();
      return 1;
    }
  } else {
    print_help();
    return 1;
  }

  Table t = Table(RULESET);

  std::vector<Lexeme> lexemes = generate_lexemes(source);
  for (Lexeme l : lexemes) {
    std::print("({},\"{}\")\n", TOKEN_TXT[std::get<0>(l)], std::get<1>(l));
  }
  Node n = t.parse(lexemes);
  std::print("{}\n", n.to_string());

  remove_expr_chain(&n);

  swap_operator_place(&n);

  printf("\n");
  std::print("{}\n", n.to_string());

  remove_useless_non_terminal(&n);

  printf("\n");
  std::print("{}\n", n.to_string());

  remove_instmt(&n);

  printf("\n");
  std::print("{}\n", n.to_string());

  remove_printexp_retexp(&n);

  printf("\n");
  std::print("{}\n", n.to_string());
}
