#include "symbol_table.hpp"
#include "../parser/ast.hpp"
#include "../parser/parser.hpp"
#include <cstddef>
#include <string>
#include <unordered_map>
#include <vector>

int Symbol_Table::contains(std::string s, std::vector<Symbol_Table> tables) {
  if (this->symbols.contains(s)) {
    return 1;
  } else {
    if (this->parent == -1) {
      return 0;
    } else {
      return tables[this->parent].contains(s, tables);
    }
  }
}

void Symbol_Table::insert(std::string s) {
  this->symbols.emplace(s, UNKNOWN_T);
}

std::vector<Symbol_Table>
generate_symbol_table_aux(Node ast, int parent, int *table_count,
                          std::vector<Symbol_Table> tables) {
  int par = (*table_count)++;
  Symbol_Table t = Symbol_Table(par, parent);
  std::vector<Node> stack;
  Node *curr = &ast;
  while (curr != NULL) {
    for (unsigned int i = 0; i < curr->children.size(); i++) {
      switch (curr->children[i].construct) {
      case ASSIGN: {
        if (!t.contains(curr->children[i].children[0].value, tables)) {
          t.insert(curr->children[i].children[0].value);
        }
      } break;
      case FUNBLOCK: {
        generate_symbol_table_aux(curr->children[i], par, table_count, tables);
      } break;

      default: {
        stack.emplace_back(curr->children[i]);
      } break;
      }
    }

    if (stack.size() != 0) {
      curr = &stack[stack.size() - 1];
      stack.pop_back();
    } else {
      curr = NULL;
    }
  }

  return tables;
}

std::vector<Table> generate_symbol_table(Node ast) { int table_count = 0; }
