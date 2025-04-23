#include "exegen/codegen.hpp"
#include "exegen/elf.hpp"
#include "lexer/lexer.hpp"
#include "parser/ast.hpp"
#include "parser/parser.hpp"
#include "semantic/checks/checks.hpp"
#include "semantic/symbol_table.hpp"
#include "tests/test_ressource.hpp"
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <ostream>
#include <print>
#include <sstream>
#include <string>
#include <vector>

#include <fstream>

void print_help() { printf("uwu\n"); }

int main(int argc, char **argv) {

  std::vector<std::string> arguments(argv + 1, argv + argc);
  std::string source;
  std::string out;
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
      out = "a.out";
      if (source.size() == 0) {
        std::print("File not found or empty\n");
        std::exit(1);
      }
    } else if (arguments.size() == 2 && arguments[0] == "-stdin") {
      source = std::string(arguments[1]);
    } else if (arguments.size() == 1 && arguments[0] == "-test") {
      test();
    } else if (arguments.size() == 2 &&
               arguments[0][0] != '-') { // Files that will be compiled must not
                                         // start with a `-`
      std::ifstream t(arguments[0]);
      std::stringstream buffer;
      buffer << t.rdbuf();
      source = buffer.str();
      if (source.size() == 0) {
        std::print("File not found or empty\n");
        std::exit(1);
      }
      out = std::string(arguments[1]);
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
  // for (Lexeme l : lexemes) {
  //   std::print("({},\"{}\")\n", TOKEN_TXT[std::get<0>(l)], std::get<1>(l));
  // }
  Node *n = t.parse(lexemes);
  from_tree_to_ast(n);
  // printf("\\Tree ");
  // std::print("{}\n", n->to_string());
  // printf("\n");
  bool no_error = true;
  std::vector<SymbolTable> symbol_table = generate_symbol_table(n, &no_error);

  std::print("{}", symbol_table_vec_to_string(symbol_table));

  bool is_ok = true;
  is_ok = check_list_range(n) && is_ok;
  is_ok = check_parameter_number(n, &symbol_table) && is_ok;
  is_ok = check_function_in_arithmetic(n, &symbol_table) && is_ok;
  is_ok = check_dead_code(n) && is_ok;
  is_ok = check_zero_division(n) && is_ok;

  if (!is_ok) {
    delete n;
    return 1;
  }

  // printf("size = %d\n", (int)symbol_table.size());
  // printf("\n\n");
  //
  // std::print("{}", R"(
  // \documentclass{article}
  // \usepackage[utf8]{inputenc}
  // \usepackage{tikz, tikz-qtree}
  // \usepackage[paperheight=20in,paperwidth=100in,margin=1in,heightrounded]{geometry}
  //
  // \title{abrre}
  // \author{e8658u }
  // \date{November 2024}
  //
  // \begin{document}
  // )");
  // printf("\\Tree ");
  // std::print("{}\n", n->to_string());
  //
  // std::print("{}\n", "\\end{document}");

  auto a = generate_file(gen_code(n, &symbol_table, 0));
  std::ofstream(out, std::ios::binary).write((const char *)&a[0], a.size());

  delete n;
  std::println("erthfjgfhtdgrwsef<qz");
  return 0;
}
