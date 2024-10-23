#include "lexer.hpp"
#include "../utils.hpp"

#define keyword_lex(keyw, tok)                                                 \
  if (*buffer == keyw) {                                                       \
    buffer->clear();                                                           \
    return tok;                                                                \
  }
void empty_and_push(std::string *buffer, Token tok, std::vector<Lexeme> *out) {
  out->emplace_back(tok, *buffer);
  buffer->clear();
}

Lexeme string_lit(size_t *i, std::string *buffer, std::string *source,
                  std::vector<Lexeme> *out) {
  (*i)++;
  for (;; (*i)++) {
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

char peek(size_t i, std::string *source) {
  if (i + 1 < source->length())
    return (*source)[i + 1];
  return EOF;
}

char not_peek(size_t i, std::string *source) {
  if (i < source->length())
    return (*source)[i];
  return EOF;
}

void int_lit(size_t *i, std::string *buffer, std::string *source,
             std::vector<Lexeme> *out) {
  for ((*i)++; *i < source->length(); (*i)++) {
    char c = (*source)[*i];
    if (isalpha(c) || c == '_') {
      out->emplace_back(ERROR, "IDs cannot start with digits");
      return buffer->clear();
    }
    if (isdigit(c))
      buffer->push_back((*source)[*i]);
    else {
      (*i)--;
      return empty_and_push(buffer, INT, out);
    }
  }
  (*i)--;
  return empty_and_push(buffer, INT, out);
}

void push(char c, std::string *buffer) { buffer->insert(buffer->end(), c); }

Token keyword(size_t *i, std::string *buffer, std::string *source) {
  for (; is_idchar((*source)[*i]); (*i)++) {
    buffer->push_back((*source)[*i]);
  }
  keyword_lex("for", FOR);
  keyword_lex("in", IN);
  keyword_lex("if", IF);
  keyword_lex("else", ELSE);
  keyword_lex("True", TRUE);
  keyword_lex("False", FALSE);
  // keyword_lex("while", WHILE);
  keyword_lex("print", PRINT);
  keyword_lex("return", RETURN);
  keyword_lex("None", NONE);
  keyword_lex("def", DEF);
  keyword_lex("or", OR);
  keyword_lex("and", AND);
  keyword_lex("not", NOT);
  return IDENT;
}
std::vector<Lexeme> generate_lexemes(std::string source) {
  int glob_indent = 0;

  std::string buffer;

  std::vector<Lexeme> out;
  out.reserve(source.length() / 5);

  for (size_t i = 0; i < source.length();
       i++) { // we assume that the buffer is clear at the start of every
              // iteration of the loop, if not it has to be fixed URGENTLY
    switch (source[i]) {
    case ',': {
      empty_and_push(&buffer, COMMA, &out);
      break;
    }
    case '"': {
      Lexeme l = string_lit(&i, &buffer, &source, &out);
      empty_and_push(&buffer, STR, &out);
      break;
    }
    // operators
    case '+': {
      empty_and_push(&buffer, PLUS, &out);
      break;
    }
    case '-': {
      empty_and_push(&buffer, MINUS, &out);
      break;
    }
    case '*': {
      empty_and_push(&buffer, STAR, &out);
      break;
    }
    case '(': {
      empty_and_push(&buffer, LPAREN, &out);
      break;
    }
    case ')': {
      empty_and_push(&buffer, RPAREN, &out);
      break;
    }
    case '[': {
      empty_and_push(&buffer, LBRACK, &out);
      break;
    }
    case ']': {
      empty_and_push(&buffer, RBRACK, &out);
      break;
    }
    case ':': {
      empty_and_push(&buffer, COLON, &out);
      break;
    }
    case '%': {
      empty_and_push(&buffer, MOD, &out);
      break;
    }
    case '/': {
      if (peek(i, &source) == '/') {
        empty_and_push(&buffer, DIV, &out);
        i++;
      } else
        out.emplace_back(ERROR, "character '/' can only be part of \"//\"");
      empty_and_push(&buffer, DIV, &out);
      break;
    }
    // int literals
    case '0': {
      if (is_idchar(peek(i, &source)))
        out.emplace_back(ERROR, "Leading 0s are not allowed");
      else {
        buffer.push_back(source[i]);
        empty_and_push(&buffer, INT, &out);
      }
      break;
    }
    case '1':
    case '2':
    case '3':
    case '4':
    case '5':
    case '6':
    case '7':
    case '8':
    case '9': {
      buffer.push_back(source[i]);
      int_lit(&i, &buffer, &source, &out);
      break;
    }
    case 'f':
    case 'i':
    case 'e':
    case 'T':
    case 'F':
    case 'w':
    case 'p':
    case 'r':
    case 'N':
    case 'd':
    case 'a':
    case 'n':
    case 'o': {
      empty_and_push(&buffer, keyword(&i, &buffer, &source), &out);
      i--;
      break;
    }
    case '=':
    case '<':
    case '>':
    case '!': {
      buffer.push_back(source[i]);
      char n = peek(i, &source);
      if (n == '=') {
        i++;
        buffer.push_back(source[i]);
        empty_and_push(&buffer, COMP, &out);
      } else {
        if (source[i] == '=') {
          empty_and_push(&buffer, ASSIGN, &out);
        } else if (source[i] == '!') {
          buffer = "Unexpected character";
          empty_and_push(&buffer, ERROR, &out);
        } else {
          empty_and_push(&buffer, COMP, &out);
        }
      }
      break;
    }
    case '\n': {
      empty_and_push(&buffer, NEWLINE, &out);
      int cur_indent = 0;
      while (peek(i, &source) == ' ') {
        cur_indent++;
        i++;
      }
      int delta = glob_indent - cur_indent;
      if (delta < 0) {
        for (; delta != 0; delta++) {
          empty_and_push(&buffer, BEGIN, &out);
        }
      } else {
        for (; delta != 0; delta--) {
          empty_and_push(&buffer, END, &out);
        }
      }
      glob_indent = cur_indent;
      break;
    }
    case ' ': {
      break;
    }
    default: { // The default case is for IDENTIFIER, otherwise there would be a
               // LOT of cases.
      if (isalpha((source)[i])) {
        for (; is_idchar((source)[i]); i++) {
          buffer.push_back((source)[i]);
        }
        empty_and_push(&buffer, IDENT, &out);
        i--;
      } else {
        buffer = "Unexpected character";
        empty_and_push(&buffer, ERROR, &out);
      }
      break;
    }
    }
  }

  while (glob_indent-- != 0) {
    empty_and_push(&buffer, END, &out);
  }

  return out;
}
