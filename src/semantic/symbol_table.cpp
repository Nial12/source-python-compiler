#include "symbol_table.hpp"
#include "../lexer/token.hpp"
#include "../parser/parser.hpp"
#include <cstddef>
#include <cstdio>
#include <print>
#include <string>
#include <unordered_map>
#include <vector>

int SymbolTable::contains(std::string s, std::vector<SymbolTable> *tables) {
  if (this->symbols.contains(s)) {
    return 1;
  } else {
    if (this->parent == -1) {
      return 0;
    } else {
      return (*tables)[this->parent].contains(s, tables);
    }
  }
}

SymbolTable::SymbolTable(int number, int parent,
                         std::unordered_map<std::string, Symbol> symbols) {
  this->number = number;
  this->parent = parent;
  this->symbols = symbols;
}

void SymbolTable::insert(std::string s) {
  std::vector<Type> subtypes = std::vector<Type>();
  this->insert(s, Symbol(UNKNOWN_T, subtypes));
}

void SymbolTable::insert(std::string s, Symbol sy) {
  this->symbols.emplace(s, sy);
}

void generate_symbol_table_aux_fun(Node *child, int number, int *table_count,
                                   std::vector<SymbolTable> *tables,
                                   SymbolTable t) {

  (*tables).insert(tables->begin() + ++(*table_count),
                   SymbolTable(*table_count, number,
                               std::unordered_map<std::string, Symbol>()));

  if (!t.contains(child->children[0].value, tables)) {
    std::vector<Type> v;
    for (unsigned int i = 0; i < child->children.size() - 2; i++) {
      // This is where you are supposed to put the the types of the function's
      // arguments
      v.push_back(UNKNOWN_T);
    }
    t.insert(child->children[0].value, Symbol(FUNCTION_T, v));
  } else {
    // This function's name shadows another variable
  }

  for (unsigned int i = 1; i < child->children.size() - 2; i++) {
    if (!t.contains(child->children[i].value, tables)) {
      (*tables)[*table_count].insert(child->children[i].value);
    } else {
      // This parameter of the function shadows another variable
    }
  }

  generate_symbol_table_aux(child, table_count, tables);
}

void generate_symbol_table_aux(Node *ast, int *table_count,
                               std::vector<SymbolTable> *tables) {
  int number = *table_count;
  SymbolTable t = (*tables)[number];
  std::vector<Node *> node_stack;
  std::vector<Node *> fun_stack;
  Node *curr = ast;
  while (curr != NULL) {
    for (unsigned int i = 0; i < curr->children.size(); i++) {
      Node *child = &curr->children[i];
      switch (child->construct) {
      case ASSIGN: {
        if (!t.contains(child->children[0].value, tables)) {
          t.insert(child->children[0].value);
        }
      } break;
      case FUNBLOCK: {
        fun_stack.push_back(child);
        if (!t.contains(child->children[0].value, tables)) {
          t.insert(child->children[0].value);
        } else {
          // Warning the function's name shadows a variable
        }
      } break;

      default: {
        node_stack.push_back(child);
      } break;
      }
    }

    if (node_stack.size()) {
      curr = node_stack[node_stack.size() - 1];
      node_stack.pop_back();
    } else {
      curr = NULL;
    }
  }

  // This part initializes the symbol table for the function that were declared
  // in this scope
  Node *child = fun_stack[0];
  for (unsigned int i = 0; i < fun_stack.size(); child = fun_stack[i++]) {
    generate_symbol_table_aux_fun(child, number, table_count, tables, t);
  }
}

std::vector<SymbolTable> generate_symbol_table(Node *ast) {
  int table_count = 0;
  std::vector<SymbolTable> tables = std::vector<SymbolTable>();
  tables.push_back(
      SymbolTable(0, -1, std::unordered_map<std::string, Symbol>()));
  generate_symbol_table_aux(ast, &table_count, &tables);
  return tables;
}
