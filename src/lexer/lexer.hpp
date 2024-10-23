//! @file lexer.hpp
#pragma once

#include <string>
#include <utility>
#include <vector>

#include "token.hpp"

typedef std::pair<Token, std::string> Lexeme;

Token keyword(int *i, std::string *buffer, std::string *source);

std::vector<Lexeme> generate_lexemes(std::string source);

void empty_and_push(std::string *buffer, Token tok, std::vector<Lexeme> *out);
