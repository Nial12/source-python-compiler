#include "symbol_table.hpp"
#include "../lexer/token.hpp"
#include "../parser/parser.hpp"
#include <cstddef>
#include <cstdio>
#include <print>
#include <string>
#include <unordered_map>
#include <vector>

int Symbol_Table::contains(std::string s, std::vector<Symbol_Table> *tables) {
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

void Symbol_Table::insert(std::string s) {
  std::vector<Type> subtypes;
  this->insert(s, Symbol(UNKNOWN_T, subtypes));
}

void Symbol_Table::insert(std::string s, Symbol sy) {
  this->symbols.emplace(s, sy);
}

std::vector<Symbol_Table> *
generate_symbol_table_aux(Node ast, int parent, int *table_count,
                          std::vector<Symbol_Table> *tables) {
  int number = *table_count;
  printf("aux, parent = %d, number = %d\n", parent, number);
  Symbol_Table t = (*tables)[number];
  std::print("table size = {}\n", tables->size());
  std::vector<Node *> node_stack;
  std::vector<Node *> fun_stack;
  Node *curr = &ast;
  while (curr != NULL) {
    for (unsigned int i = 0; i < curr->children.size(); i++) {
      Node *child = &curr->children[i];
      switch (child->construct) {
      case ASSIGN: {
        // std::print("assign, {}\n", child->children[0].value);
        if (!t.contains(child->children[0].value, tables)) {
          t.insert(child->children[0].value);
        }
      } break;
      case FUNBLOCK: {
        // printf("FUNBLOCK\n");
        // generate_symbol_table_aux(*child, number, table_count, tables);
        fun_stack.emplace_back(child);
        if (!t.contains(child->children[0].value, tables)) {
          t.insert(child->children[0].value);
        } else {
          // Warning the function's name shadows a variable
        }
      } break;

      default: {
        // std::print("constrcut = {}\n", object_to_string(child->construct));
        node_stack.emplace_back(child);
      } break;
      }
    }

    if (node_stack.size() != 0) {
      curr = node_stack[node_stack.size() - 1];
      node_stack.pop_back();
    } else {
      curr = NULL;
    }
  }

  // This part initializes the symbol table for the function that were declared
  // in this scope
  Node *child;
  for (unsigned int i = 0; i < fun_stack.size(); child = fun_stack[i++]) {
    (*tables)[++(*table_count)] = Symbol_Table(
        *table_count, number, std::unordered_map<std::string, Symbol>());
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

    generate_symbol_table_aux(*child, number, table_count, tables);
  }

  return tables;
}

std::vector<Symbol_Table> *generate_symbol_table(Node ast) {
  int table_count = 0;
  printf("not aux\n");
  std::vector<Symbol_Table> *tables = new std::vector<Symbol_Table>;
  (*tables).push_back(
      Symbol_Table(0, -1, std::unordered_map<std::string, Symbol>()));
  generate_symbol_table_aux(ast, -1, &table_count, tables);
  return tables;
}
