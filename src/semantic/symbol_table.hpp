//! @file symbol_table.hpp
#pragma once

#include "../parser/ast.hpp"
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

struct SymbolTable {
  int number;
  int parent;
  std::unordered_map<std::string, Symbol> symbols;

  int contains(std::string, std::vector<SymbolTable> *);
  void insert(std::string);
  void insert(std::string, Symbol);

  SymbolTable(int number, int parent, std::unordered_map<std::string, Symbol>);
};

void generate_symbol_table_aux_fun(Node *child, int number, int *table_count,
                                   std::vector<SymbolTable> *tables,
                                   SymbolTable t);

void generate_symbol_table_aux(Node *ast, int *table_count,
                               std::vector<SymbolTable> *tables);

std::vector<SymbolTable> generate_symbol_table(Node *ast);
