//! @file parser.hpp
#pragma once

#include "../lexer/lexer.hpp"
#include "../lexer/token.hpp"
#include "ast.hpp"
#include <unordered_map>
#include <vector>

//! Enum of non terminals
typedef enum {
  FIL = TOKEN_LAST,
  INTERNAL_S,
  AINTERNAL,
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
  AEXPR2_,
  EXPR2_,
  AEXPR3_,
  EXPR3_,
  EXPR4_,
  AEXPR5_,
  EXPR5_,
  AEXPR6_,
  EXPR6_,
  AEXPR7_,
  EXPR7_,
  EXPR8_,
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

//! An array used to convert `NonTerminal` to string.
const std::string NONTERMINAL_TXT[] = {
    "FIL",          "INTERNAL_S",  "AFTERINTERNAL",
    "INTERNAL",     "EXPR",        "AEXPR2",
    "EXPR2",        "AEXPR3",      "EXPR3",
    "EXPR4",        "AEXPR5",      "EXPR5",
    "AEXPR6",       "EXPR6",       "AEXPR7",
    "EXPR7",        "EXPR8",       "EXPR_",
    "AEXPR2_",      "EXPR2_",      "AEXPR3_",
    "EXPR3_",       "EXPR4_",      "AEXPR5_",
    "EXPR5_",       "AEXPR6_",     "EXPR6_",
    "AEXPR7_",      "EXPR7_",      "EXPR8_",
    "PRINTEXP",     "RETEXP",      "IFBLOCK",
    "ELSEBLOCK",    "FORBLOCK",    "BLOCK",
    "IRR",          "INSTMT",      "FUNBLOCK",
    "NEWLINE_S",    "ELSEBLOCK_M", "EXPR_S",
    "EXPR_F",       "IDENT_S",     "IDENT_F",
    "BRACKEXPR",    "BRACKARGS",   "IRRPAREN",
    "BRACKARGEXPR", "AFTERSTR",    "NONTERMINAL_LAST",
};

const int END_OF_RULE = NONTERMINAL_LAST + 1;

typedef enum {
  FUNCALL = END_OF_RULE + 1,
  INDEXATION,
  LIST,
  ROOT,
} AbstractNode;

const std::string ABSTRACTNODE_TXT[] = {"FUNCALL", "INDEXATION", "LIST",
                                        "ROOT"};

//! Associates to each `NonTerminal` the set of `Token`s that can be genereated
//! in first place.
const std::unordered_map<NonTerminal, std::unordered_set<Object>> FIRST_SET = {
    {FIL,
     {NEWLINE, NOT, MINUS, LPAREN, IDENT, STR, LBRACK, PRINT, RETURN, IF, FOR,
      INT, TRUE, FALSE, NONE, DEF}},
    {INTERNAL_S,
     {NOT, MINUS, LPAREN, IDENT, STR, LBRACK, PRINT, RETURN, IF, FOR, INT, TRUE,
      FALSE, NONE, DEF}},
    {AINTERNAL,
     {NEWLINE, NOT, MINUS, LPAREN, IDENT, STR, LBRACK, PRINT, RETURN, IF, FOR,
      INT, TRUE, FALSE, NONE, DEF}},
    {INTERNAL,
     {NOT, MINUS, LPAREN, IDENT, STR, LBRACK, PRINT, RETURN, IF, FOR, INT, TRUE,
      FALSE, NONE, DEF}},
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
    {EXPR_, {NOT, MINUS, LPAREN, STR, LBRACK, INT, TRUE, FALSE, NONE}},
    {AEXPR2_, {OR}},
    {EXPR2_, {NOT, MINUS, LPAREN, STR, LBRACK, INT, TRUE, FALSE, NONE}},
    {AEXPR3_, {AND}},
    {EXPR3_, {NOT, MINUS, LPAREN, STR, LBRACK, INT, TRUE, FALSE, NONE}},
    {EXPR4_, {MINUS, LPAREN, STR, LBRACK, INT, TRUE, FALSE, NONE}},
    {AEXPR5_, {COMP}},
    {EXPR5_, {MINUS, LPAREN, STR, LBRACK, INT, TRUE, FALSE, NONE}},
    {AEXPR6_, {PLUS, MINUS}},
    {EXPR6_, {MINUS, LPAREN, STR, LBRACK, INT, TRUE, FALSE, NONE}},
    {AEXPR7_, {STAR, DIV, MOD}},
    {EXPR7_, {MINUS, LPAREN, STR, LBRACK, INT, TRUE, FALSE, NONE}},
    {EXPR8_, {LPAREN, STR, LBRACK, INT, TRUE, FALSE, NONE}},
    {PRINTEXP, {PRINT}},
    {RETEXP, {RETURN}},
    {IFBLOCK, {IF}},
    {ELSEBLOCK, {ELSE}},
    {FORBLOCK, {FOR}},
    {BLOCK,
     {NEWLINE, NOT, MINUS, LPAREN, IDENT, STR, LBRACK, PRINT, RETURN, INT, TRUE,
      FALSE, NONE}},
    {IRR, {INT, TRUE, FALSE, NONE}},
    {INSTMT,
     {NOT, MINUS, LPAREN, IDENT, STR, LBRACK, PRINT, RETURN, INT, TRUE, FALSE,
      NONE}},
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
    {INTERNAL_S, {END, END_OF_TOKEN_STREAM}},
    {AINTERNAL, {END, END_OF_TOKEN_STREAM}},
    {INTERNAL,
     {NEWLINE, NOT, MINUS, LPAREN, IDENT, STR, LBRACK, PRINT, RETURN, IF, FOR,
      END, INT, TRUE, FALSE, NONE, DEF, END_OF_TOKEN_STREAM}},
    {EXPR, {NEWLINE, RPAREN, RBRACK, COLON, COMMA}},
    {AEXPR2, {NEWLINE, RPAREN, RBRACK, COLON, COMMA}},
    {EXPR2, {NEWLINE, OR, RPAREN, RBRACK, COLON, COMMA}},
    {AEXPR3, {NEWLINE, OR, RPAREN, RBRACK, COLON, COMMA}},
    {EXPR3, {NEWLINE, OR, AND, RPAREN, RBRACK, COLON, COMMA}},
    {EXPR4, {NEWLINE, OR, AND, RPAREN, RBRACK, COLON, COMMA}},
    {AEXPR5, {NEWLINE, OR, AND, RPAREN, RBRACK, COLON, COMMA}},
    {EXPR5, {NEWLINE, OR, AND, COMP, RPAREN, RBRACK, COLON, COMMA}},
    {AEXPR6, {NEWLINE, OR, AND, COMP, RPAREN, RBRACK, COLON, COMMA}},
    {EXPR6,
     {NEWLINE, OR, AND, COMP, PLUS, MINUS, RPAREN, RBRACK, COLON, COMMA}},
    {AEXPR7,
     {NEWLINE, OR, AND, COMP, PLUS, MINUS, RPAREN, RBRACK, COLON, COMMA}},
    {EXPR7,
     {NEWLINE, OR, AND, COMP, PLUS, MINUS, STAR, DIV, MOD, RPAREN, RBRACK,
      COLON, COMMA}},
    {EXPR8,
     {NEWLINE, OR, AND, COMP, PLUS, MINUS, STAR, DIV, MOD, RPAREN, RBRACK,
      COLON, COMMA}},
    {EXPR_, {NEWLINE}},
    {AEXPR2_, {NEWLINE}},
    {EXPR2_, {NEWLINE, OR}},
    {AEXPR3_, {NEWLINE, OR}},
    {EXPR3_, {NEWLINE, OR, AND}},
    {EXPR4_, {NEWLINE, OR, AND}},
    {AEXPR5_, {NEWLINE, OR, AND}},
    {EXPR5_, {NEWLINE, OR, AND, COMP}},
    {AEXPR6_, {NEWLINE, OR, AND, COMP}},
    {EXPR6_, {NEWLINE, OR, AND, COMP, PLUS, MINUS}},
    {AEXPR7_, {NEWLINE, OR, AND, COMP, PLUS, MINUS}},
    {EXPR7_, {NEWLINE, OR, AND, COMP, PLUS, MINUS, STAR, DIV, MOD}},
    {EXPR8_, {NEWLINE, OR, AND, COMP, PLUS, MINUS, STAR, DIV, MOD}},
    {PRINTEXP, {NEWLINE}},
    {RETEXP, {NEWLINE}},
    {IFBLOCK,
     {NEWLINE, NOT, MINUS, LPAREN, IDENT, STR, LBRACK, PRINT, RETURN, IF, ELSE,
      FOR, END, INT, TRUE, FALSE, NONE, DEF, END_OF_TOKEN_STREAM}},
    {ELSEBLOCK,
     {NEWLINE, NOT, MINUS, LPAREN, IDENT, STR, LBRACK, PRINT, RETURN, IF, FOR,
      END, INT, TRUE, FALSE, NONE, DEF, END_OF_TOKEN_STREAM}},
    {FORBLOCK,
     {NEWLINE, NOT, MINUS, LPAREN, IDENT, STR, LBRACK, PRINT, RETURN, IF, FOR,
      END, INT, TRUE, FALSE, NONE, DEF, END_OF_TOKEN_STREAM}},
    {BLOCK,
     {NEWLINE, NOT, MINUS, LPAREN, IDENT, STR, LBRACK, PRINT, RETURN, IF, ELSE,
      FOR, END, INT, TRUE, FALSE, NONE, DEF, END_OF_TOKEN_STREAM}},
    {IRR,
     {NEWLINE, OR, AND, COMP, PLUS, MINUS, STAR, DIV, MOD, RPAREN, RBRACK,
      COLON, COMMA}},
    {INSTMT, {NEWLINE}},
    {FUNBLOCK,
     {NEWLINE, NOT, MINUS, LPAREN, IDENT, STR, LBRACK, PRINT, RETURN, IF, FOR,
      END, INT, TRUE, FALSE, NONE, DEF, END_OF_TOKEN_STREAM}},
    {NEWLINE_S,
     {NOT, MINUS, LPAREN, IDENT, STR, LBRACK, PRINT, RETURN, IF, FOR, END, INT,
      TRUE, FALSE, NONE, DEF, END_OF_TOKEN_STREAM}},
    {ELSEBLOCK_M,
     {NEWLINE, NOT, MINUS, LPAREN, IDENT, STR, LBRACK, PRINT, RETURN, IF, FOR,
      END, INT, TRUE, FALSE, NONE, DEF, END_OF_TOKEN_STREAM}},
    {EXPR_S, {RPAREN, RBRACK}},
    {EXPR_F, {RPAREN, RBRACK}},
    {IDENT_S, {RPAREN}},
    {IDENT_F, {RPAREN}},
    {BRACKEXPR,
     {NEWLINE, OR, AND, COMP, PLUS, MINUS, STAR, DIV, MOD, RPAREN, RBRACK,
      COLON, COMMA}},
    {BRACKARGS,
     {NEWLINE, OR, AND, COMP, PLUS, MINUS, STAR, DIV, MOD, RPAREN, RBRACK,
      COLON, COMMA}},
    {IRRPAREN, {NEWLINE}},
    {BRACKARGEXPR, {NEWLINE}},
    {AFTERSTR,
     {NEWLINE, OR, AND, COMP, PLUS, MINUS, STAR, DIV, MOD, RPAREN, RBRACK,
      COLON, COMMA}}};

//! A map to check if a `NonTerminal` is NULLABLE.
const std::unordered_map<NonTerminal, bool> NULLABLE = {
    {FIL, true},          {INTERNAL_S, true},  {AINTERNAL, true},
    {INTERNAL, false},    {EXPR, false},       {AEXPR2, true},
    {EXPR2, false},       {AEXPR3, true},      {EXPR3, false},
    {EXPR4, false},       {AEXPR5, true},      {EXPR5, false},
    {AEXPR6, true},       {EXPR6, false},      {AEXPR7, true},
    {EXPR7, false},       {EXPR8, false},      {EXPR_, false},
    {AEXPR2_, true},      {EXPR2_, false},     {AEXPR3_, true},
    {EXPR3_, false},      {EXPR4_, false},     {AEXPR5_, true},
    {EXPR5_, false},      {AEXPR6_, true},     {EXPR6_, false},
    {AEXPR7_, true},      {EXPR7_, false},     {EXPR8_, false},
    {PRINTEXP, false},    {RETEXP, false},     {IFBLOCK, false},
    {ELSEBLOCK, false},   {FORBLOCK, false},   {BLOCK, false},
    {IRR, false},         {INSTMT, false},     {FUNBLOCK, false},
    {NEWLINE_S, true},    {ELSEBLOCK_M, true}, {EXPR_S, true},
    {EXPR_F, true},       {IDENT_S, true},     {IDENT_F, true},
    {BRACKEXPR, true},    {BRACKARGS, true},   {IRRPAREN, false},
    {BRACKARGEXPR, true}, {AFTERSTR, true},
};

//! Represents a rule from a grammar, the first element is the `NonTerminal` to
//! which the rule is reduced.
typedef std::vector<Object> Rule;

#define EXPRN(og, next, opp)                                                   \
  {EXPR##og, EXPR##next, AEXPR##next}, {AEXPR##next, opp, EXPR##og}, {         \
    AEXPR##next                                                                \
  }

//! Self explanatory.
const std::vector<Rule> RULESET = {
    {FIL, NEWLINE_S, INTERNAL_S},

    {INTERNAL_S, INTERNAL, AINTERNAL},
    {INTERNAL_S},

    {AINTERNAL, NEWLINE_S, INTERNAL_S},

    {INTERNAL, FORBLOCK},
    {INTERNAL, FUNBLOCK},
    {INTERNAL, IFBLOCK, ELSEBLOCK_M},
    {INTERNAL, INSTMT, NEWLINE},

    EXPRN(, 2, OR),
    EXPRN(2, 3, AND),

    {EXPR3, NOT, EXPR3},
    {EXPR3, EXPR4},

    {EXPR4, EXPR5, AEXPR5},
    {AEXPR5, COMP, EXPR5},
    {AEXPR5},

    EXPRN(5, 6, PLUS),
    {AEXPR6, MINUS, EXPR5},

    EXPRN(6, 7, STAR),
    {AEXPR7, DIV, EXPR6},
    {AEXPR7, MOD, EXPR6},

    {EXPR7, MINUS, EXPR7},
    {EXPR7, EXPR8},

    {EXPR8, IRR},
    {EXPR8, LPAREN, EXPR, RPAREN, BRACKEXPR},
    {EXPR8, IDENT, BRACKARGS},
    {EXPR8, STR, AFTERSTR},
    {EXPR8, LBRACK, EXPR_F, RBRACK},

    {EXPR_, EXPR2_, AEXPR2_},

    {AEXPR2_, OR, EXPR},
    {AEXPR2_},

    {EXPR2_, EXPR3_, AEXPR3_},

    {AEXPR3_, AND, EXPR2},
    {AEXPR3_},

    {EXPR3_, NOT, EXPR3},
    {EXPR3_, EXPR4_},

    {EXPR4_, EXPR5_, AEXPR5_},

    {AEXPR5_, COMP, EXPR5},
    {AEXPR5_},

    {EXPR5_, EXPR6_, AEXPR6_},

    {AEXPR6_, PLUS, EXPR5},
    {AEXPR6_, MINUS, EXPR5},
    {AEXPR6_},

    {EXPR6_, EXPR7_, AEXPR7_},

    {AEXPR7_, STAR, EXPR6},
    {AEXPR7_, DIV, EXPR6},
    {AEXPR7_, MOD, EXPR6},
    {AEXPR7_},

    {EXPR7_, MINUS, EXPR7},
    {EXPR7_, EXPR8_},

    {EXPR8_, IRR},
    {EXPR8_, LPAREN, EXPR, RPAREN, BRACKEXPR},
    {EXPR8_, STR, AFTERSTR},
    {EXPR8_, LBRACK, EXPR_F, RBRACK},

    {PRINTEXP, PRINT, EXPR},

    {RETEXP, RETURN, EXPR},

    {IFBLOCK, IF, EXPR, COLON, BLOCK},

    {ELSEBLOCK, ELSE, COLON, BLOCK},

    {FORBLOCK, FOR, IDENT, IN, EXPR, COLON, BLOCK},

    {BLOCK, INSTMT, NEWLINE},
    {BLOCK, NEWLINE, BEGIN, FIL, END},

    {IRR, INT},
    {IRR, TRUE},
    {IRR, FALSE},
    {IRR, NONE},

    {INSTMT, EXPR_},
    {INSTMT, PRINTEXP},
    {INSTMT, RETEXP},
    {INSTMT, IDENT, BRACKARGEXPR},

    {FUNBLOCK, DEF, IDENT, LPAREN, IDENT_F, RPAREN, COLON, BLOCK},

    {NEWLINE_S, NEWLINE, NEWLINE_S},
    {NEWLINE_S},

    {ELSEBLOCK_M, ELSEBLOCK},
    {ELSEBLOCK_M},

    {EXPR_S, COMMA, EXPR, EXPR_S},
    {EXPR_S},

    {EXPR_F, EXPR, EXPR_S},
    {EXPR_F},

    {IDENT_S, COMMA, IDENT, IDENT_S},
    {IDENT_S},

    {IDENT_F, IDENT, IDENT_S},
    {IDENT_F},

    {BRACKEXPR, LBRACK, EXPR, RBRACK},
    {BRACKEXPR},

    {BRACKARGS, LBRACK, EXPR, RBRACK, BRACKARGS},
    {BRACKARGS, LPAREN, EXPR_F, RPAREN, BRACKARGS},
    {BRACKARGS},

    {IRRPAREN, IRR},
    {IRRPAREN, LPAREN, EXPR, RPAREN},

    {BRACKARGEXPR, BRACKARGS},
    {BRACKARGEXPR, ASSIGN, EXPR},

    {AFTERSTR, LBRACK, EXPR, RBRACK},
    {AFTERSTR},
};

//! Struct used to store the parsing table.
struct Table {
  std::optional<Rule> t[(int)NONTERMINAL_LAST - (int)TOKEN_LAST][TOKEN_LAST];

  Table(std::vector<Rule>);
  std::optional<Rule> get(Object i, Object j);
  Node parse(std::vector<Lexeme> input);
};
