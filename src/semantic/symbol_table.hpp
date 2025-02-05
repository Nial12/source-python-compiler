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
  int arg_nb;
};

struct Table {
  int number;
  int parent;
  std::unordered_map<std::string, Symbol> symbols;

  Table(int parent, int number);
};
