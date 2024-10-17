#pragma once

#include <string>
#include <utility>
#include <vector>

#include "token.hpp"

typedef std::pair<Token, std::string> Lexeme;

std::vector<Lexeme> generate_lexemes(std::string source);
