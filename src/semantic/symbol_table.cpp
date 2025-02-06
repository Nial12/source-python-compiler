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
  int number = (*table_count)++;

  printf("aux, parent = %d, number = %d\n", parent, number);
  Symbol_Table t = Symbol_Table(number, parent);
  tables->emplace_back(t);
  std::print("table size = {}\n", tables->size());
  std::vector<Node *> stack;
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
        generate_symbol_table_aux(*child, number, table_count, tables);
      } break;

      default: {
        // std::print("constrcut = {}\n", object_to_string(child->construct));
        stack.emplace_back(child);
      } break;
      }
    }

    if (stack.size() != 0) {
      curr = stack[stack.size() - 1];
      stack.pop_back();
    } else {
      curr = NULL;
    }
  }

  return tables;
}

std::vector<Symbol_Table> *generate_symbol_table(Node ast) {
  int table_count = 0;
  printf("not aux\n");
  std::vector<Symbol_Table> tables;
  return generate_symbol_table_aux(ast, -1, &table_count, &tables);
}
