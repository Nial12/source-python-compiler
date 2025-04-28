#include "../../parser/parser.hpp"
#include "checks.hpp"
#include <optional>
#include <print>

bool is_function(std::string ident, std::vector<SymbolTable> *tables,
                 int parent) {
  SymbolTable t = (*tables)[parent];
  std::optional<Symbol> s = t.get(ident, tables);
  if (!s.has_value())
    return false;
  if (s.value().type == FUNCTION_T)
    return true;
  return false;
}

bool check_function_in_arithmetic(Node *n, std::vector<SymbolTable> *tables,
                                  int parent) {
  bool out = true;

  for (Node c : n->children) {
    int new_parent = parent;
    switch (c.construct) {
    case PLUS:
    case MINUS:
    case STAR:
    case DIV:
    case COMP:
    case NOT:
    case OR:
    case AND:
    case MOD:
    case INDEXATION:
      for (Node c2 : c.children)
        if (c2.construct == IDENT && is_function(c2.value, tables, parent)) {
          std::print("\x1b[38:5:9mERROR\x1b[0m {} : function identifier \"{}\" "
                     "cannot be used in an arithmetic context\n",
                     c2.position.to_string(), c2.value);
          out = false;
        }

      break;
    case ASSIGN:
      if (c.children[0].construct == IDENT &&
          is_function(c.children[0].value, tables, parent)) {
        std::print("\x1b[38:5:9mERROR\x1b[0m {} : function identifier \"{}\" "
                   "cannot be assigned to\n",
                   c.children[0].position.to_string(), c.children[0].value);
        out = false;
      }

      break;
    case IFBLOCK:
      if (c.children[0].construct == IDENT &&
          is_function(c.children[0].value, tables, parent)) {
        std::print("\x1b[38:5:9mERROR\x1b[0m {} : function identifier \"{}\" "
                   "cannot be used in an arithmetic context\n",
                   c.children[0].position.to_string(), c.children[0].value);
        out = false;
      }

      break;
    case FORBLOCK:
      if (c.children[0].construct == IDENT &&
          is_function(c.children[0].value, tables, parent)) {
        std::print("\x1b[38:5:9mERROR\x1b[0m {} : function identifier \"{}\" "
                   "cannot be used in an arithmetic context\n",
                   c.children[0].position.to_string(), c.children[0].value);
        out = false;
      }
      if (c.children[1].construct == IDENT &&
          is_function(c.children[1].value, tables, parent)) {
        std::print("\x1b[38:5:9mERROR\x1b[0m {} : function identifier \"{}\" "
                   "cannot be used in an arithmetic context\n",
                   c.children[1].position.to_string(), c.children[1].value);
        out = false;
      }
      break;
    case FUNBLOCK:
      if (c.children[0].construct == IDENT) {
        new_parent = get_table_index_from_parent_and_name(tables, parent,
                                                          c.children[0].value);
      }
      break;
    }
    out = check_function_in_arithmetic(&c, tables, new_parent) ? out : false;
  }
  return out;
}

bool check_function_in_arithmetic(Node *n, std::vector<SymbolTable> *tables) {
  return check_function_in_arithmetic(n, tables, 0);
}
