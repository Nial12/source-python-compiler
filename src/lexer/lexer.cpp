#include "lexer.hpp"
#include "../utils.hpp"

void empty_and_push(std::string *buffer, Token tok, std::vector<Lexeme> *out) {
  out->emplace_back(tok, *buffer);
  buffer->clear();
}

Lexeme string_lit(int *i, std::string *buffer, std::string *source) {}

void int_lit(int *i, std::string *buffer, std::string *source, std::vector<Lexeme> *out) {
  for(*i++;*i<source->length();*i++){
    char c = peek(*i,source);
    if(isalpha(c) || c=='_')
      out->emplace_back(ERROR, "IDs cannot start with digits");
      return buffer->clear();
    
    if(isdigit(c))
      buffer->push_back(peek(*i,source));
    else
      return empty_and_push(buffer,INT,out);
  }
}

char peek(int i, std::string *source){
  if(i<source->length())
    return (*source)[i];
  return EOF;
}

void push(char c, std::string* buffer){
  buffer->insert(buffer->end(),c);
}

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

    //operators
    case '+':
      empty_and_push(&buffer,PLUS,&out);
      break;
    case '-':
      empty_and_push(&buffer,MINUS,&out);
      break;
    case '*':
      empty_and_push(&buffer,STAR,&out);
      break;
    case '(':
      empty_and_push(&buffer,LPAREN,&out);
      break;
    case ')':
      empty_and_push(&buffer,RPAREN,&out);
      break;
    case '[':
      empty_and_push(&buffer,LBRACK,&out);
      break;
    case ']':
      empty_and_push(&buffer,RBRACK,&out);
      break;
    case ':':
      empty_and_push(&buffer,COLON,&out);
      break;
    case '%':
      empty_and_push(&buffer,MOD,&out);
      break;
    case '/':
      if(peek(i+1,&source)=='/')
        empty_and_push(&buffer,DIV,&out);
        break;
      out.emplace_back(ERROR, "character '/' can only be part of \"//\"");
      
    //int literals
    case '0':
      if(is_idchar(peek(i+1,&source)))
        out.emplace_back(ERROR, "Trailing 0s are not allowed");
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
      buffer.push_back(source[i]);
      int_lit(&i, &buffer, &source, &out);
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
