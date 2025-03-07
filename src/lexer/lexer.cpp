#include "lexer.hpp"
#include "../utils.hpp"
#include <format>

#define keyword_lex(keyw, tok)                                                 \
  if (*buffer == keyw) {                                                       \
    buffer->clear();                                                           \
    return tok;                                                                \
  }

std::string gen_error(std::string msg) { return std::format("{}", msg); }

void empty_and_push(std::string *buffer, Token tok, std::vector<Lexeme> *out,
                    size_t line_number, size_t i, size_t newline_pos) {
  out->emplace_back(tok, *buffer,
                    Position{line_number + 1, i - newline_pos + 1});
  buffer->clear();
}

Lexeme string_lit(size_t *i, std::string *buffer, std::string *source,
                  std::vector<Lexeme> *out, size_t line_number,
                  size_t newline_pos) {
  (*i)++;
  for (;; (*i)++) {
    if (*i >= source->length()) {
      // error : non terminated string (aled)
      return std::tuple(ERROR, gen_error("unterminated string"),
                        Position{line_number + 1, *i - newline_pos + 1});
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
        out->emplace_back(ERROR,
                          gen_error(std::format(
                              "invalid escape sequence '\\{}'", (*source)[*i])),
                          Position{line_number + 1, *i - newline_pos + 1});
        break;
      }
    } else if ((*source)[*i] == '"') {

      return std::tuple(STR, *buffer,
                        Position{line_number + 1, *i - newline_pos + 1});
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
             std::vector<Lexeme> *out, size_t line_number, size_t newline_pos) {
  for ((*i)++; *i < source->length(); (*i)++) {
    char c = (*source)[*i];
    if (isalpha(c) || c == '_') {
      out->emplace_back(ERROR, gen_error("IDs cannot start with digits"),
                        Position{line_number + 1, *i - newline_pos + 1});
      return buffer->clear();
    }
    if (isdigit(c))
      buffer->push_back((*source)[*i]);
    else {
      (*i)--;
      return empty_and_push(buffer, INT, out, line_number, *i, newline_pos);
    }
  }
  (*i)--;
  return empty_and_push(buffer, INT, out, line_number, *i, newline_pos);
}

bool is_line_empty(int i, std::string *source) {
  while ((*source)[i] != '\n' && (*source)[i] != EOF) {
    if ((*source)[i] == ' ')
      i++;
    else if ((*source)[i] == '#')
      return true;
    else
      return false;
  }
  return true;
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
  size_t line_number = 0;
  size_t newline_pos = 0;

  std::string buffer;

  std::vector<Lexeme> out;
  out.reserve(source.length() / 5);

  for (size_t i = 0; i < source.length();
       i++) { // we assume that the buffer is clear at the start of every
              // iteration of the loop, if not it has to be fixed URGENTLY
    switch (source[i]) {
    case ',': {
      empty_and_push(&buffer, COMMA, &out, line_number, i, newline_pos);
      break;
    }
    case '"': {
      Lexeme l =
          string_lit(&i, &buffer, &source, &out, line_number, newline_pos);
      empty_and_push(&buffer, STR, &out, line_number, i, newline_pos);
      break;
    }
    // operators
    case '+': {
      empty_and_push(&buffer, PLUS, &out, line_number, i, newline_pos);
      break;
    }
    case '-': {
      empty_and_push(&buffer, MINUS, &out, line_number, i, newline_pos);
      break;
    }
    case '*': {
      empty_and_push(&buffer, STAR, &out, line_number, i, newline_pos);
      break;
    }
    case '(': {
      empty_and_push(&buffer, LPAREN, &out, line_number, i, newline_pos);
      break;
    }
    case ')': {
      empty_and_push(&buffer, RPAREN, &out, line_number, i, newline_pos);
      break;
    }
    case '[': {
      empty_and_push(&buffer, LBRACK, &out, line_number, i, newline_pos);
      break;
    }
    case ']': {
      empty_and_push(&buffer, RBRACK, &out, line_number, i, newline_pos);
      break;
    }
    case ':': {
      empty_and_push(&buffer, COLON, &out, line_number, i, newline_pos);
      break;
    }
    case '%': {
      empty_and_push(&buffer, MOD, &out, line_number, i, newline_pos);
      break;
    }
    case '/': {
      if (peek(i, &source) == '/') {
        empty_and_push(&buffer, DIV, &out, line_number, i, newline_pos);
        i++;
      } else {
        out.emplace_back(ERROR,
                         gen_error("character '/' can only be part of \"//\""),
                         Position{line_number + 1, i - newline_pos + 1});
        empty_and_push(&buffer, DIV, &out, line_number, i, newline_pos);
      }
      break;
    }
    // int literals
    case '0': {
      if (is_idchar(peek(i, &source)))
        out.emplace_back(ERROR, gen_error("Leading 0s are not allowed"),
                         Position{line_number + 1, i - newline_pos + 1});
      else {
        buffer.push_back(source[i]);
        empty_and_push(&buffer, INT, &out, line_number, i, newline_pos);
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
      int_lit(&i, &buffer, &source, &out, line_number, newline_pos);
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
      empty_and_push(&buffer, keyword(&i, &buffer, &source), &out, line_number,
                     i, newline_pos);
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
        empty_and_push(&buffer, COMP, &out, line_number, i, newline_pos);
      } else {
        if (source[i] == '=') {
          empty_and_push(&buffer, ASSIGN, &out, line_number, i, newline_pos);
        } else if (source[i] == '!') {
          buffer = gen_error(

              std::format("Unexpected character '{}': expected '='", n));
          empty_and_push(&buffer, ERROR, &out, line_number, i, newline_pos);
        } else {
          empty_and_push(&buffer, COMP, &out, line_number, i, newline_pos);
        }
      }
      break;
    }
    case '\n': {
      empty_and_push(&buffer, NEWLINE, &out, line_number, i, newline_pos);
      line_number++;
      newline_pos = i;
      while (is_line_empty(i + 1, &source)) {
        // we do not count empty lines for the scope
        i++;
        while (source[i] != '\n' && source[i] != EOF)
          i++;
        empty_and_push(&buffer, NEWLINE, &out, line_number, i, newline_pos);
        line_number++;
        newline_pos = i;
      }
      int cur_indent = 0;
      while (peek(i, &source) == ' ') {
        cur_indent++;
        i++;
      }
      int delta = glob_indent - cur_indent;
      if (delta < 0) {
        for (; delta != 0; delta++) {
          empty_and_push(&buffer, BEGIN, &out, line_number, i, newline_pos);
        }
      } else {
        for (; delta != 0; delta--) {
          empty_and_push(&buffer, NEWLINE, &out, line_number, i, newline_pos);
          empty_and_push(&buffer, END, &out, line_number, i, newline_pos);
        }
      }
      glob_indent = cur_indent;
      break;
    }
    case ' ': {
      break;
    }
    case '#': {
      while (peek(i, &source) != '\n' && peek(i, &source) != EOF) {
        i++;
      }
      break;
    }
    default: { // The default case is for IDENTIFIER, otherwise there would be a
               // LOT of cases.
      if (isalpha((source)[i])) {
        for (; is_idchar((source)[i]); i++) {
          buffer.push_back((source)[i]);
        }
        empty_and_push(&buffer, IDENT, &out, line_number, i, newline_pos);
        i--;
      } else {
        buffer = gen_error(std::format("Unexpected character: {}", source[i]));
        empty_and_push(&buffer, ERROR, &out, line_number, i, newline_pos);
      }
      break;
    }
    }
  }

  while (glob_indent-- != 0) {
    empty_and_push(&buffer, NEWLINE, &out, line_number, 0, 0);
    empty_and_push(&buffer, END, &out, line_number, 0, 0);
  }

  return out;
}

std::string Position::to_string() {
  return std::format("({}, {})", (int)this->line, (int)this->column);
}

bool operator==(const Position &p1, const Position &p2) {
  return (p1.column == p2.column) && (p1.line == p2.line);
}

bool operator!=(const Position &p1, const Position &p2) {
  return (p1.column != p2.column) || (p1.line != p2.line);
}

bool operator<=(const Position &p1, const Position &p2) {
  if (p1.line <= p2.line) {
    return p1.column <= p2.column;
  } else {
    return false;
  }
}

bool operator>=(const Position &p1, const Position &p2) {
  if (p1.line >= p2.line) {
    return p1.column >= p2.column;
  } else {
    return false;
  }
}

bool operator>(const Position &p1, const Position &p2) {
  if (p1.line >= p2.line) {
    return p1.column > p2.column;
  } else {
    return false;
  }
}

bool operator<(const Position &p1, const Position &p2) {
  if (p1.line <= p2.line) {
    return p1.column < p2.column;
  } else {
    return false;
  }
}
