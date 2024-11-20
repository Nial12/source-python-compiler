//! @file parser.hpp
#pragma once

#include "../lexer/lexer.hpp"
#include "../lexer/token.hpp"
#include "ast.hpp"
#include <unordered_map>
#include <unordered_set>
#include <vector>

typedef enum {
  FIL = TOKEN_LAST,
  NEWLINE_S,
  // ...
  NONTERMINAL_LAST,
} NonTerminal;

const int EMPTY_WORD = NONTERMINAL_LAST;
const int END_OF_TOKEN_STREAM = EMPTY_WORD + 1;
const int END_OF_RULE = END_OF_TOKEN_STREAM + 1;

const std::unordered_map<NonTerminal, std::unordered_set<Object>> FIRST_SET = {
    {FIL,
     {NEWLINE, LPAREN, STR, NOT, LBRACK, IDENT, PRINT, RETURN, IF, FOR, INT,
      TRUE, FALSE, NONE, DEF}},
    {NEWLINE_S, {NEWLINE}},
    // ...
};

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

typedef std::vector<Object> Rule;

struct Table {
  Rule t[(int)NONTERMINAL_LAST - (int)TOKEN_LAST][TOKEN_LAST];

  Table(std::vector<Rule>);
  Rule get(Object i, Object j);
  Node parse(std::vector<Lexeme> input);
};
