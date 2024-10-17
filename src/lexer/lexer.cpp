#include "lexer.hpp"

void empty_and_push(std::string *buffer, Token tok, std::vector<Lexeme> *out) {
  out->emplace_back(tok, *buffer);
  buffer->clear();
}

Lexeme string_lit(int *i, std::string *buffer, std::string *source) {}

Lexeme int_lit(int *i, std::string *buffer, std::string *source) {}

Lexeme keyword(int *i, std::string *buffer, std::string *source) {
  for (;; *i++) {
  }
}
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
    case '0':

      break;
    case '1':
    case '2':
    case '3':
    case '4':
    case '5':
    case '6':
    case '7':
    case '8':
    case '9':
      int_lit(&i, &buffer, &source);
      break;

    case 'f':
    case 'i':
    case 'e':
    case 'T':
    case 'F':
    case 'w':
    case 'p':
    case 'r':
    case 'N':
      keyword(&i, &buffer, &source);
      break;
    }
  }

  return out;
}
