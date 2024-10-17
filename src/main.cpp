#include "lexer/lexer.hpp"
#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

void print_help() { printf("uwu"); }

int main(int argc, char **argv) {
  std::vector<std::string> arguments(argv + 1, argv + argc);
  std::string source;
  if (arguments.size() >= 1) {
    if (arguments[0] == "-h") {
      print_help();
      return 0;
    }

    if (arguments.size() == 1) {
      std::ifstream t("file.txt");
      std::stringstream buffer;
      buffer << t.rdbuf();
      source = buffer.str();
    } else if (arguments.size() == 2 && arguments[0] == "-stdin") {
      source = arguments[1];
    } else {
      print_help();
      return 1;
    }
  } else {
    print_help();
    return 1;
  }

  generate_lexemes(source);
}
