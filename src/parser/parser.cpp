#include "parser.hpp"
#include <unordered_set>
#include <vector>

bool is_terminal(Object i) { return i < TOKEN_LAST; }

