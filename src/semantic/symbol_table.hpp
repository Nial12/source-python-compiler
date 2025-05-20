//! @file symbol_table.hpp
#pragma once

#include "../parser/ast.hpp"
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

enum Type {
  NONE_T = 0,
  BOOL_T,
  INT_T,
  STRING_T,
  LIST_T,
  FUNCTION_T,
  UNKNOWN_T,
};

const std::string TYPE_TXT[] = {
    "NONE_T", "BOOL_T",     "INT_T",     "STRING_T",
    "LIST_T", "FUNCTION_T", "UNKNOWN_T",
};

struct Symbol {
  Type type;
  std::vector<Type> subtypes;
  Position p;
  int id;

  bool is_stack;
  size_t replacement_index;
  size_t stack_offset;

  std::string to_string();
  void set_replacement_index(size_t i) {
    this->is_stack = false;
    this->replacement_index = i;
  }
  void set_stack_offset(size_t s) {
    this->is_stack = true;
    this->stack_offset = s;
  }

  // Symbol(Type type, std::vector<Type> subtypes, Position p, int id,
  //        bool is_stack, size_t replacement_index, size_t stack_offset);
  // Symbol(Type type, std::vector<Type> subtypes, Position p);
  // Symbol(Type type, std::vector<Type> subtypes);
  // Symbol();
};

struct SymbolTable {
  // Index of the TDS in the vector `tables`
  int number;
  // Index of the parent TDS in the vector `tables` or -1 if it is the TDS of
  // the function `@main`
  int parent;
  // Name of the function that matches this TDS, `@main` if it is the main body
  // of the file.
  std::string function;
  // Hashmap that links the symbol's name and the symbol
  std::unordered_map<std::string, Symbol> symbols;
  // A pointer to the vector that contains all the files TDSs
  std::vector<SymbolTable> *tables;

  bool contains(std::string name, std::vector<SymbolTable> *tables);
  bool contains(std::string name);
  bool assign_contains(std::string name, std::vector<SymbolTable> *tables,
                       Position p);
  bool assign_contains(std::string name, Position p);

  std::optional<Symbol> get(std::string, std::vector<SymbolTable> *);
  std::optional<Symbol> get(std::string s);

  void insert(std::string);
  void insert(std::string, Symbol);
  void insert(Node *);
  std::string to_string();

  SymbolTable(int number, int parent, std::string function,
              std::unordered_map<std::string, Symbol>,
              std::vector<SymbolTable> *tables);

  Symbol operator[](std::string);

private:
  void replace(std::string name, std::vector<SymbolTable> *tables, Symbol s);
  void replace(std::string name, Symbol s);
};

void generate_symbol_table_aux_fun(Node *child, int number,
                                   std::string function, int *table_count,
                                   std::vector<SymbolTable> *tables,
                                   bool *no_error);

void generate_symbol_table_aux(Node *ast, int *table_count,
                               std::vector<SymbolTable> *tables,
                               bool *no_error);

std::vector<SymbolTable> generate_symbol_table(Node *ast, bool *no_error);

std::string symbol_table_vec_to_string(std::vector<SymbolTable> tables);

int get_table_index_from_parent_and_name(std::vector<SymbolTable> *tables,
                                         unsigned int parent, std::string name);
