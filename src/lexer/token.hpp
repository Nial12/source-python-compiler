//! @file token.hpp
#include <string>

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
  NOT,
  COMP,
  PLUS,
  MINUS,
  STAR,
  DIV,
  ASSIGN,
  LBRACK,
  RBRACK,
  LPAREN,
  RPAREN,
  COMMA,
  IDENT,
  COLON,
  MOD,
  ERROR,
} Token;

const std::string TOKEN_TXT[] = {
    "INT",   "STR",   "NEWLINE", "BEGIN",  "END",    "DEF",    "ELSE",
    "FOR",   "IF",    "TRUE",    "FALSE",  "IN",     "PRINT",  "RETURN",
    "NONE",  "OR",    "AND",     "NOT",    "COMP",   "PLUS",   "MINUS",
    "STAR",  "DIV",   "ASSIGN",  "LBRACK", "RBRACK", "LPAREN", "RPAREN",
    "COMMA", "IDENT", "COLON",   "MOD",    "ERROR",
};
