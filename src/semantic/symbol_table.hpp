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
  UNKNOWN_T,
};

struct Symbol {
  Type type;
  std::vector<Type> subtypes;
};

struct Symbol_Table {
  int number;
  int parent;
  std::unordered_map<std::string, Symbol> symbols;

  int contains(std::string, std::vector<Symbol_Table>);
  void insert(std::string);
  void insert(std::string, Symbol);
};
