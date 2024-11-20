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
  REXTP,
  IFBLOCK,
  ELSEBLOCK,
  FORBLOCK,
  BLOCK,
  IRR,
  INSTMT,
  FUNBLOCK,
  NEWLINE_S,
  ELSEBLOCK_m,
  EXPR_S,
  EXPR_F,
  BRACKEXPR,
  BRACKARgS,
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
    {NEWLINE_S, {NEWLINE}},
    // ...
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

const std::unordered_map<NonTerminal, bool> NULLABLE = {
    {FIL, true},
    {NEWLINE_S, true},
};

//! Represents a rule from a grammar, the first element is the `NonTerminal` to which the rule is reduced.
typedef std::vector<Object> Rule;

#define EXPRN(og,next,opp) \
{EXPR##og,EXPR##next,AEXPR##next},\
\
  {AEXPR##next,opp,EXPR##og},\
  {AEXPR##next},\

const std::vector<Rule> RULESET = {
  {FIL,NEWLINE_S,INTERNAL_S},

  {INTERNAL_S,INTERNAL,INTERNAL_S},
  {INTERNAL_S},
  {INTERNAL_S,INSTMT,AFTERINSTMT},

  {AFTERINSTMT},
  {AFTERINSTMT,NEWLINE},

  {INTERNAL,FORBLOCK},
  {INTERNAL,FUNBLOCK},
  {INTERNAL,IFBLOCK,ELSEBLOCK_M},

  {EXPR,EXPR2,AEXPR2},

  {AEXPR2,OR,EXPR},
  {AEXPR2},
};

struct Table {
  Rule t[(int)NONTERMINAL_LAST - (int)TOKEN_LAST][TOKEN_LAST];

  Table(std::vector<Rule>);
  Rule get(Object i, Object j);
};
