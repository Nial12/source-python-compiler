#include "lexer.hpp"

void empty_and_push(std::string *buffer, Token tok, std::vector<Lexeme> *out) {
  out->emplace_back(tok, *buffer);
  buffer->clear();
}

Lexeme string_lit(int *i, std::string *buffer, std::string *source) {}

std::vector<Lexeme> generate_lexemes(std::string source) {
  int cur_indent = 0;
  int glob_indent = 0;

  std::string buffer;

  std::vector<Lexeme> out;
  out.reserve(source.length() / 5);

  for (int i = 0; i < source.length(); i++) {
    switch (source[i]) {
    case ',':

      break;
    }
  }

  return out;
}
