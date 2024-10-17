//! @file lexer.hpp
#pragma once

#include <string>
#include <utility>
#include <vector>

#include "token.hpp"

typedef std::pair<Token, std::string> Lexeme;

Lexeme identifier(int *i, std::string *buffer, std::string *source);

Lexeme keyword(int *i, std::string *buffer, std::string *source);

std::vector<Lexeme> generate_lexemes(std::string source);
