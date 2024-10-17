#include "lexer.hpp"

void empty_and_push(std::string *buffer, Token tok, std::vector<Lexeme> *out) {
  out->emplace_back(tok, *buffer);
  buffer->clear();
}

Lexeme string_lit(int *i, std::string *buffer, std::string *source) {}

Lexeme keyword(int *i, std::string *buffer, std::string *source) {
  for (;;) {
    switch ((*source)[*i]) {
    case 'f':
      if ((*source)[*i + 1] == 'o')
        if ((*source)[*i + 2] == 'r')
          if ((*source)[*i + 3]) {
            buffer->insert(buffer->end(), (*source)[*i]);
            buffer->insert(buffer->end(), (*source)[*i + 1]);
            buffer->insert(buffer->end(), (*source)[*i + 2]);
          }
      break;
    case 'i':
      break;
    case 'e':
      break;
    case 'T':
      break;
    case 'F':
      break;
    case 'w':
      break;
    case 'p':
      break;
    case 'r':
      break;
    case 'N':
      break;
    }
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
