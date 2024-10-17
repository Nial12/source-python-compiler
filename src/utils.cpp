#include "utils.hpp"

#include <cctype>

int is_idchar(char c) { return isalnum(c) or c == '_'; }