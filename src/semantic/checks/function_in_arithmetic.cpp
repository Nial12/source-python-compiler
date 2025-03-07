#include "checks.hpp"
#include <print>

bool is_function(std::string ident, std::vector<SymbolTable> *table) {
  for (SymbolTable t : *table)
    if (t.symbols.contains(ident))
      if (t.symbols[ident].type == FUNCTION_T)
        return true;
  return false;
}

bool check_function_in_arithmetic(Node *n, std::vector<SymbolTable> *table) {

  bool out = true;

  for (Node c : n->children) {
    switch (c.construct) {
    case PLUS:
    case MINUS:
    case STAR:
    case DIV:
    case COMP:
    case NOT:
    case OR:
    case AND:
    case ASSIGN:
    case MOD:
    case INDEXATION:
      for (Node c2 : c.children)
        if (c2.construct == IDENT && is_function(c2.value, table)) {
          std::print(
              "\x1b[38:5:9mERROR\x1b[0m ({},{}) : function identifier \"{}\" "
              "cannot be used in an arithmetic context\n",
              c2.position.line, c2.position.column, c2.value);
          out = false;
        }

      break;
    case IFBLOCK:
      if (c.children[0].construct == IDENT &&
          is_function(c.children[0].value, table)) {
        std::print(
            "\x1b[38:5:9mERROR\x1b[0m ({},{}) : function identifier \"{}\" "
            "cannot be used in an arithmetic context\n",
            c.children[0].position.line, c.children[0].position.column,
            c.children[0].value);
        out = false;
      }

      break;
    case FORBLOCK:
      if (c.children[0].construct == IDENT &&
          is_function(c.children[0].value, table)) {
        std::print(
            "\x1b[38:5:9mERROR\x1b[0m ({},{}) : function identifier \"{}\" "
            "cannot be used in an arithmetic context\n",
            c.children[0].position.line, c.children[0].position.column,
            c.children[0].value);
        out = false;
      }
      if (c.children[1].construct == IDENT &&
          is_function(c.children[1].value, table)) {
        std::print(
            "\x1b[38:5:9mERROR\x1b[0m ({},{}) : function identifier \"{}\" "
            "cannot be used in an arithmetic context\n",
            c.children[1].position.line, c.children[1].position.column,
            c.children[1].value);
        out = false;
      }
      break;
    }
    out = check_list_range(&c) ? out : false;
  }
  return out;
}
