//! @file checks.hpp
#pragma once

#include "../../parser/ast.hpp"
#include "../symbol_table.hpp"

bool check_parameter_number(Node *n, std::vector<SymbolTable> *tables);
bool check_list_range(Node *n);
bool check_function_in_arithmetic(Node *n, std::vector<SymbolTable> *table);
bool check_zero_division(Node *n);
bool check_dead_code(Node *n);
