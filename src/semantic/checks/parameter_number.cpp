#include "checks.hpp"

bool parameter_number(Node *n, std::vector<SymbolTable> tables) {
  if (n->construct == FUNCALL) {
    std::string ident = n->children[0].value;

    if (ident == "len" or ident == "range" or ident == "list") {
      if (n->children.size() == 2)
        return true;
      return false;
    }

    for (auto t = tables.begin(); t != tables.end(); t++)
      if (t->symbols.contains(ident)) {
        Symbol s = t->symbols.at(ident);
        if (s.type != FUNCTION_T)
          return false;
        if (s.subtypes.size() == n->children.size() - 1)
          return false;
      }
  } else
    for (auto i = n->children.begin(); i != n->children.end(); i++)
      if (!parameter_number(&*i, tables))
        return false;
  return true;
}
