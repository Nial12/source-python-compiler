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
  IDENT_S,
  IDENT_F,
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
  {AEXPR##next}\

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

  EXPRN(,2,OR),
  EXPRN(2,3,AND),

  {EXPR3,NOT,EXPR3},
  {EXPR3,EXPR4},

  EXPRN(4,5,COMP),

  EXPRN(5,6,PLUS),
  {AEXPR6,MINUS,EXPR5},

  EXPRN(6,7,STAR),
  {AEXPR7,DIV,EXPR6},
  {AEXPR7,MOD,EXPR6},

  {EXPR7,MINUS,EXPR7},
  {EXPR7,EXPR8},

  {EXPR8,IRR},
  {EXPR8,LPAREN,EXPR,RPAREN,BRACKEXPR},
  {EXPR8,IDENT,BRACKARGS},
  {EXPR8,STR,AFTERSTR},  
  {EXPR8,LPAREN,EXPR_F,RBRACK},

  {EXPR_,IRR},
  {EXPR_,LPAREN,EXPR,RPAREN,BRACKEXPR},
  {EXPR_,STR,AFTERSTR},
  {EXPR_,NOT,IRRPAREN},
  {EXPR_,LPAREN,EXPR_F,RBRACK},

  {PRINTEXP,PRINT,EXPR},

  {RETEXP,PRINT,EXPR},

  {IFBLOCK,IF,EXPR,COLON,BLOCK},

  {ELSEBLOCK,ELSE,COLON,BLOCK},

  {FORBLOCK,FOR,IDENT,IN,EXPR,COLON,BLOCK},

  {BLOCK,INSTMT,NEWLINE},
  {BLOCK,NEWLINE,BEGIN,FIL,END},

  {IRR,INT},
  {IRR,TRUE},
  {IRR,FALSE},
  {IRR,NONE},

  {INSTMT,EXPR_},
  {INSTMT,PRINTEXP},
  {INSTMT,RETEXP},
  {INSTMT,IDENT,BRACKARGEXPR},

  {FUNBLOCK,DEF,IDENT,LPAREN,IDENT_F,RPAREN,COMMA,BLOCK},

  {NEWLINE_S,NEWLINE,NEWLINE_S},
  {NEWLINE_S},

  {ELSEBLOCK_M,ELSEBLOCK},
  {ELSEBLOCK_M},

  {EXPR_S,COMMA,EXPR,EXPR_S},
  {EXPR_S},

  {EXPR_F,EXPR,EXPR_S},
  {EXPR_F},

  {BRACKEXPR,LBRACK,EXPR,RBRACK},
  {BRACKEXPR},

  {BRACKARGS,LBRACK,EXPR,RBRACK,BRACKARGS},
  {BRACKARGS,LPAREN,EXPR_F,RPAREN,BRACKARGS},
  {BRACKARGS},

  {IRRPAREN,IRR},
  {IRRPAREN,LPAREN,EXPR,RPAREN},

  {BRACKARGEXPR,BRACKARGS},
  {BRACKARGEXPR,ASSIGN,EXPR},

  {AFTERSTR,LBRACK,EXPR,RBRACK},
  {AFTERSTR},
};

struct Table {
  Rule t[(int)NONTERMINAL_LAST - (int)TOKEN_LAST][TOKEN_LAST];

  Table(std::vector<Rule>);
  Rule get(Object i, Object j);
};
