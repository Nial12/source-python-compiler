#include "symbol_table.hpp"
#include "../lexer/token.hpp"
#include "../parser/parser.hpp"
#include <cstddef>
#include <cstdio>
#include <ostream>
#include <print>
#include <string>
#include <unordered_map>
#include <vector>

std::string Symbol::to_string() {
  if (this->type != FUNCTION_T) {
    return std::string(TYPE_TXT[this->type]);
  } else {
    std::string str = std::string(TYPE_TXT[this->type]) + "(";
    for (Type t : this->subtypes) {
      str = str + TYPE_TXT[t] + ", ";
    }
    str.erase(str.size() - 1);
    str[str.size() - 1] = ')';
  }
  return "";
}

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
  std::println("hop {}", s);
  this->insert(s, Symbol(UNKNOWN_T, subtypes));
}

void SymbolTable::insert(std::string s, Symbol sy) {
  std::println("{}", symbol_table_to_string(*this));
  auto a = this->symbols.emplace(s, sy);
  bool b = a.second;
  std::println("{}", symbol_table_to_string(*this));
  std::println("woooo {} witch {}", b, s);
}

void generate_symbol_table_aux_fun(Node *child, int number, int *table_count,
                                   std::vector<SymbolTable> *tables,
                                   SymbolTable t) {
  std::println("print hashmap 1.5 {}", symbol_table_to_string((*tables)[0]));
  (*table_count)++;
  (*tables).insert(tables->begin() + *table_count,
                   SymbolTable(*table_count, number,
                               std::unordered_map<std::string, Symbol>()));

  std::println("print hashmap 1 {}", symbol_table_to_string((*tables)[0]));
  // if (!t.contains(child->children[0].value, tables)) {
  //   std::vector<Type> v;
  //   for (unsigned int i = 0; i < child->children.size() - 2; i++) {
  //     // This is where you are supposed to put the the types of the
  //     function's
  //     // arguments
  //     v.push_back(UNKNOWN_T);
  //   }
  //   t.insert(child->children[0].value, Symbol(FUNCTION_T, v));
  // } else {
  //   // This function's name shadows another variable
  // }
  for (unsigned int i = 1; i < child->children.size() - 1; i++) {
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

  if (ast->construct == FUNBLOCK) {
    for (unsigned int i = 1; i < ast->children.size() - 1; i++) {
      if (!t.contains(ast->children[i].value, tables)) {
        t.insert(ast->children[i].value);
      } else {
        // Warning the function's parameter shadows a variable
      }
    }
  }
  std::vector<Node *> node_stack;
  std::vector<Node *> fun_stack;
  Node *curr = ast;
  while (curr != NULL) {
    for (unsigned int i = 0; i < curr->children.size(); i++) {
      Node *child = &curr->children[i];
      switch (child->construct) {
      case ASSIGN: {
        if (child->children[0].construct == IDENT) {
          if (!t.contains(child->children[0].value, tables)) {
            std::println("blob {}", child->children[0].value.length());
            std::println("Nyaaa {} Nyaaa {}", child->children[0].value, number);
            t.insert(child->children[0].value);
          }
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

    std::println("print hashmap 4 {}", symbol_table_to_string((*tables)[0]));
    if (node_stack.size()) {
      curr = node_stack[node_stack.size() - 1];
      node_stack.pop_back();
    } else {
      curr = NULL;
    }
  }

  // This part initializes the symbol table for the function that were
  // declared in this scope
  std::println("print hashmap 3 {}", symbol_table_to_string((*tables)[0]));
  Node *child = fun_stack[0];
  for (unsigned int i = 0; i < fun_stack.size(); child = fun_stack[i++]) {
    generate_symbol_table_aux_fun(child, number, table_count, tables, t);
  }

  std::println("table size = {}, number = {}", (*tables)[number].symbols.size(),
               number);
}

std::vector<SymbolTable> generate_symbol_table(Node *ast) {
  int table_count = 0;
  std::vector<SymbolTable> tables = std::vector<SymbolTable>();
  tables.push_back(
      SymbolTable(0, -1, std::unordered_map<std::string, Symbol>()));
  generate_symbol_table_aux(ast, &table_count, &tables);
  return tables;
}

std::string symbol_table_to_string(SymbolTable table) {
  std::string str = std::string("Number = ");
  str = str + std::to_string(table.number) + "\n";
  str = str + "Parent = " + std::to_string(table.parent) + "\n";
  for (auto kv : table.symbols) {
    str = str + kv.first + " " + kv.second.to_string() + "\n";
  }

  return str;
}

std::string symbol_table_vec_to_string(std::vector<SymbolTable> tables) {
  unsigned int i = 0;
  std::string str = std::string();
  for (; i < tables.size() - 1; i++) {
    str = str + symbol_table_to_string(tables[i]) +
          "\n"
          "--------------------------------------------------------------------"
          "-------------" +
          "\n\n";
  }

  str = str + symbol_table_to_string(tables[i]);

  return str;
}
