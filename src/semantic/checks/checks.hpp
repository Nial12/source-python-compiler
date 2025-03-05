//! @file checks.hpp
#pragma once

#include "../../parser/ast.hpp"
#include "../../parser/parser.hpp"
#include "../symbol_table.hpp"

bool parameter_number(Node *n, std::vector<SymbolTable> tables);
