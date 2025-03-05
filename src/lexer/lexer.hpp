//! @file lexer.hpp
#pragma once

#include <string>
#include <vector>

#include "token.hpp"

struct Position {
  size_t line;
  size_t column;

  std::string to_string();
};

bool operator==(const Position &p1, const Position &p2);
bool operator<=(const Position &p1, const Position &p2);
bool operator>=(const Position &p1, const Position &p2);
bool operator!=(const Position &p1, const Position &p2);
bool operator>(const Position &p1, const Position &p2);
bool operator<(const Position &p1, const Position &p2);

//! a lexeme, a token and information attached to it.
typedef std::tuple<Token, std::string, Position> Lexeme;

//! consumes characters until the end of an identifier and returns a token
//! associated with the keyword or IDENT if no keyword was matched
Token keyword(int *i, std::string *buffer, std::string *source);

//! generates a vector of lexemes corresponding to the source code provided
std::vector<Lexeme> generate_lexemes(std::string source);

//! the lexeme `(tok,*buffer)` is pushed into `out` and `buffer` is emptied
void empty_and_push(std::string *buffer, Token tok, std::vector<Lexeme> *out,
                    size_t line_number, size_t i, size_t newline_pos);
