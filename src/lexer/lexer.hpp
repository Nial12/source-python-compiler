//! @file lexer.hpp
#pragma once

#include <format>
#include <string>
#include <utility>
#include <vector>

#include "token.hpp"

//! a lexeme, a token and information attached to it.
typedef std::pair<Token, std::string> Lexeme;

//! consumes characters until the end of an identifier and returns a token
//! associated with the keyword or IDENT if no keyword was matched
Token keyword(int *i, std::string *buffer, std::string *source);

//! generates a vector of lexemes corresponding to the source code provided
std::vector<Lexeme> generate_lexemes(std::string source);

//! the lexeme `(tok,*buffer)` is pushed into `out` and `buffer` is emptied
void empty_and_push(std::string *buffer, Token tok, std::vector<Lexeme> *out);
