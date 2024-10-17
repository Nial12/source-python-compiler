//! @file token.hpp
#pragma once

typedef enum {
  INT,
  STR,
  NEWLINE,
  BEGIN,
  END,
  DEF,
  ELSE,
  FOR,
  IF,
  TRUE,
  FALSE,
  IN,
  PRINT,
  RETURN,
  NONE,
  OR,
  AND,
  COMP,
  PLUS,
  MINUS,
  STAR,
  DIV,
  LBRACK,
  RBRACK,
  LPAREN,
  RPAREN,
  COMMA,
  IDENT
} Token;
