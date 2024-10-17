#include "lexer.hpp"
#include "utils.hpp"

#define keyword_lex(keyw, tok)                                                 \
  if (*buffer == keyw) {                                                       \
    buffer->clear();                                                           \
    return tok;                                                                \
  }
void empty_and_push(std::string *buffer, Token tok, std::vector<Lexeme> *out) {
  out->emplace_back(tok, *buffer);
  buffer->clear();
}

Lexeme string_lit(int *i, std::string *buffer, std::string *source) {}

Lexeme int_lit(int *i, std::string *buffer, std::string *source) {}

Token keyword(int *i, std::string *buffer, std::string *source) {
  for (; is_idchar((*source)[*i]); *i++) {
    buffer->push_back((*source)[*i]);
  }
  keyword_lex("for", FOR);
  keyword_lex("in", IN);
  keyword_lex("if", IF);
  keyword_lex("else", ELSE);
  keyword_lex("True", TRUE);
  keyword_lex("False", FALSE);
  // keyword_lex("while", WHILE)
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
  int cur_indent = 0;
  int glob_indent = 0;

  std::string buffer;

  std::vector<Lexeme> out;
  out.reserve(source.length() / 5);

  for (int i = 0; i < source.length();
       i++) { // we assume that the buffer is clear at the start of every
              // iteration of the loop, if not it has to be fixed URGENTLY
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
    case 'd':
    case 'a':
    case 'n':
    case 'o':
      empty_and_push(&buffer, keyword(&i, &buffer, &source), &out);
      break;
    default: // The default case is for IDENTIFIER, otherwise there would be a
             // LOT of cases.
      if (isalpha((source)[i])) {
        for (; is_idchar((source)[i]); i++) {
          buffer.push_back((source)[i]);
        }
      } else {
        buffer = "Unexpected character";
        empty_and_push(&buffer, ERROR, &out);
        i++;
      }
      break;
    }
  }

  return out;
}
