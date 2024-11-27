//! @file token.hpp
#pragma once

#include <string>

//! A token
typedef enum {
  //! integer literal
  INT,
  //! string literal
  STR,
  //! a newline
  NEWLINE,
  //! begining of a block
  BEGIN,
  //! ending of a block
  END,
  //! def keyword
  DEF,
  //! else keyword
  ELSE,
  //! for keyword
  FOR,
  //! if keyword
  IF,
  //! True keyword
  TRUE,
  //! False keyword
  FALSE,
  //! in keyword
  IN,
  //! print keyword
  PRINT,
  //! return keyword
  RETURN,
  //! none keyword
  NONE,
  //! or keyword
  OR,
  //! and keyword
  AND,
  //! not keyword
  NOT,
  //! comparison operators (==,<,<=,>=,>,!=)
  COMP,
  //! + operator
  PLUS,
  //! - operator
  MINUS,
  //! * operator
  STAR,
  //! // operator
  DIV,
  // assignation (=)
  ASSIGN,
  //! left square bracket
  LBRACK,
  //! right square bracket
  RBRACK,
  //! left parenthesis
  LPAREN,
  //! right parenthesis
  RPAREN,
  //! comma
  COMMA,
  //! identifier
  IDENT,
  //! colon
  COLON,
  //! % operator
  MOD,
  //! lexer error
  ERROR,
  //! token vectors size mismatch
  SIZE_MISMATCH,
  END_OF_TOKEN_STREAM,
  //! not an actual token, just the number of elements in `Token`
  TOKEN_LAST,
} Token;

//! string array containing token names for printing purposes
const std::string TOKEN_TXT[] = {
    "INT",
    "STR",
    "NEWLINE",
    "BEGIN",
    "END",
    "DEF",
    "ELSE",
    "FOR",
    "IF",
    "TRUE",
    "FALSE",
    "IN",
    "PRINT",
    "RETURN",
    "NONE",
    "OR",
    "AND",
    "NOT",
    "COMP",
    "PLUS",
    "MINUS",
    "STAR",
    "DIV",
    "ASSIGN",
    "LBRACK",
    "RBRACK",
    "LPAREN",
    "RPAREN",
    "COMMA",
    "IDENT",
    "COLON",
    "MOD",
    "ERROR",
    "SIZE_MISMATCH",
    "END_OF_TOKEN_STREAM",
};
