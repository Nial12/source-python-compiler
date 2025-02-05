//! @file symbol_table.hpp
#pragma once

#include <string>
#include <unordered_map>
#include <vector>

enum Type {
  NONE_T,
  BOOL_T,
  INT_T,
  STRING_T,
  LIST_T,
  FUNCTION_T,
};

struct Symbol {
  Type type;
  std::vector<Type> subtypes;
};

struct Table {
  int number;
  std::unordered_map<std::string, Symbol> symbols;
};
