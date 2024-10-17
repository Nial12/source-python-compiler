#include "lexer.hpp"

void empty_and_push(std::string *buffer, Token tok, std::vector<Lexeme> *out) {
  out->emplace_back(tok, *buffer);
  buffer->clear();
}

Lexeme string_lit(int *i, std::string *buffer, std::string *source,
                  std::vector<Lexeme> *out) {
  (*i)++;
  for (;;) {
    if (*i >= source->length()) {
      // error : non terminated string (aled)
      return std::pair(ERROR, "unterminated string");
    }
    if ((*source)[*i] == '\\') {
      (*i)++;
      switch ((*source)[*i]) {
      case 'n':
        buffer->push_back('\n');
        break;
      case '"':
        buffer->push_back('"');
        break;
      default:
        out->emplace_back(ERROR, "invalid escape sequence");
        break;
      }
    } else if ((*source)[*i] == '"') {

      return std::pair(STR, *buffer);
    } else {
      buffer->push_back((*source)[*i]);
    }
  }
  __builtin_unreachable();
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
      empty_and_push(&buffer, COMMA, &out);
      break;
    case '"':
      Lexeme l = string_lit(&i, &buffer, &source, &out);
      empty_and_push(&buffer, STR, &out);
      break;
    }
  }

  return out;
}
