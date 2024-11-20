//! @file parser.hpp
#pragma once

#include "../lexer/token.hpp"
#include <unordered_map>
#include <unordered_set>
#include <vector>

//! Enum of non terminals
typedef enum {
  FIL = TOKEN_LAST,
  INTERNAL_S,
  AFTERINSTMT,
  INTERNAL,
  EXPR,
  AEXPR2,
  EXPR2,
  AEXPR3,
  EXPR3,
  EXPR4,
  AEXPR5,
  EXPR5,
  AEXPR6,
  EXPR6,
  AEXPR7,
  EXPR7,
  EXPR8,
  EXPR_,
  PRINTEXP,
  RETEXP,
  IFBLOCK,
  ELSEBLOCK,
  FORBLOCK,
  BLOCK,
  IRR,
  INSTMT,
  FUNBLOCK,
  NEWLINE_S,
  ELSEBLOCK_M,
  EXPR_S,
  EXPR_F,
  BRACKEXPR,
  BRACKARGS,
  IRRPAREN,
  BRACKARGEXPR,
  AFTERSTR,
  NONTERMINAL_LAST,
} NonTerminal;

//! Indicates the end of a token stream
const int END_OF_TOKEN_STREAM = NONTERMINAL_LAST;

//! Indicates either a `Token`, a `NonTerminal` or `END_OF_TOKEN_STREAM`
typedef int Object;

//! Associates to each `NonTerminal` the set of `Token`s that can be genereated
//! in first place.
const std::unordered_map<NonTerminal, std::unordered_set<Object>> FIRST_SET = {
    {FIL,
     {NEWLINE, LPAREN, STR, NOT, LBRACK, IDENT, PRINT, RETURN, IF, FOR, INT,
      TRUE, FALSE, NONE, DEF}},
    {INTERNAL_S,
     {NOT, LPAREN, IDENT, STR, LBRACK, PRINT, RETURN, IF, FOR, INT, TRUE, FALSE,
      NONE, DEF}},
    {AFTERINSTMT, {NEWLINE}},
    {INTERNAL, {IF, FOR, DEF}},
    {EXPR, {NOT, MINUS, LPAREN, IDENT, STR, LBRACK, INT, TRUE, FALSE, NONE}},
    {AEXPR2, {OR}},
    {EXPR2, {NOT, MINUS, LPAREN, IDENT, STR, LBRACK, INT, TRUE, FALSE, NONE}},
    {AEXPR3, {AND}},
    {EXPR3, {NOT, MINUS, LPAREN, IDENT, STR, LBRACK, INT, TRUE, FALSE, NONE}},
    {EXPR4, {MINUS, LPAREN, IDENT, STR, LBRACK, INT, TRUE, FALSE, NONE}},
    {AEXPR5, {COMP}},
    {EXPR5, {MINUS, LPAREN, IDENT, STR, LBRACK, INT, TRUE, FALSE, NONE}},
    {AEXPR6, {PLUS, MINUS}},
    {EXPR6, {MINUS, LPAREN, IDENT, STR, LBRACK, INT, TRUE, FALSE, NONE}},
    {AEXPR7, {STAR, DIV, MOD}},
    {EXPR7, {MINUS, LPAREN, IDENT, STR, LBRACK, INT, TRUE, FALSE, NONE}},
    {EXPR8, {LPAREN, IDENT, STR, LBRACK, INT, TRUE, FALSE, NONE}},
    {EXPR_, {NOT, LPAREN, STR, LBRACK, INT, TRUE, FALSE, NONE}},
    {PRINTEXP, {PRINT}},
    {RETEXP, {RETURN}},
    {IFBLOCK, {IF}},
    {ELSEBLOCK, {ELSE}},
    {FORBLOCK, {FOR}},
    {BLOCK,
     {NEWLINE, NOT, LPAREN, IDENT, STR, LBRACK, PRINT, RETURN, INT, TRUE, FALSE,
      NONE}},
    {IRR, {INT, TRUE, FALSE, NONE}},
    {INSTMT,
     {NOT, LPAREN, IDENT, STR, LBRACK, PRINT, RETURN, INT, TRUE, FALSE, NONE}},
    {FUNBLOCK, {DEF}},
    {NEWLINE_S, {NEWLINE}},
    {ELSEBLOCK_M, {ELSE}},
    {EXPR_S, {COMMA}},
    {EXPR_F, {NOT, MINUS, LPAREN, IDENT, STR, LBRACK, INT, TRUE, FALSE, NONE}},
    {IDENT_S, {COMMA}},
    {IDENT_F, {IDENT}},
    {BRACKEXPR, {LBRACK}},
    {BRACKARGS, {LPAREN, LBRACK}},
    {IRRPAREN, {LPAREN, INT, TRUE, FALSE, NONE}},
    {BRACKARGEXPR, {LPAREN, LBRACK, ASSIGN}},
    {AFTERSTR, {LBRACK}},

};

//! Associates to each `NonTerminal` the set of `Token`s that can follow said
//! `NonTerminal`.
const std::unordered_map<NonTerminal, std::unordered_set<Object>> FOLLOW_SET = {
    {FIL, {END, END_OF_TOKEN_STREAM}},
    {NEWLINE_S,
     {LPAREN, STR, NOT, LBRACK, IDENT, PRINT, RETURN, IF, FOR, END, INT, TRUE,
      FALSE, NONE, DEF, END_OF_TOKEN_STREAM}},
    // ...
};

const std::unordered_map<NonTerminal, bool> NULLABLE = {
    {FIL, true},
    {NEWLINE_S, true},
};

//! Represents a rule from a grammar, the first element is the `NonTerminal` to
//! which the rule is reduced.
typedef std::vector<Object> Rule;

struct Table {
  Rule t[(int)NONTERMINAL_LAST - (int)TOKEN_LAST][TOKEN_LAST];

  Table(std::vector<Rule>);
  Rule get(Object i, Object j);
};
