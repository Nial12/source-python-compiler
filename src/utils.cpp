#include "utils.hpp"
#include "lexer/token.hpp"
#include "parser/parser.hpp"

#include <cctype>
#include <format>

int is_idchar(char c) { return isalnum(c) or c == '_'; }

std::string object_to_string(Object o) {
  if (o < TOKEN_LAST)
    return TOKEN_TXT[o];
  else if (o < NONTERMINAL_LAST)
    return NONTERMINAL_TXT[o - TOKEN_LAST];
  else
    return std::format("{}", o);
}
