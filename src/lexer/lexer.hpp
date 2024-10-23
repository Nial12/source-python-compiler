//! @file lexer.hpp
#pragma once

#include <format>
#include <string>
#include <utility>
#include <vector>

#include "token.hpp"

typedef std::pair<Token, std::string> Lexeme;

Token keyword(int *i, std::string *buffer, std::string *source);

std::vector<Lexeme> generate_lexemes(std::string source);
