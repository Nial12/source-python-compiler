#include "../../parser/parser.hpp"
#include "checks.hpp"
#include <print>

bool check_parameter_number(Node *n, std::vector<SymbolTable> *tables,
                            int parent) {
  bool out = true;
  for (Node c : n->children) {
    int new_parent = parent;
    switch (c.construct) {
    case FUNCALL: {
      std::string ident = c.children[0].value;

      if (ident == "len" || ident == "range" || ident == "list") {
        if (c.children.size() != 2) {
          std::print(
              "\x1b[38:5:9mERROR\x1b[0m : {} parameters passed to built-in "
              "function {},  "
              "{} requires exactly 1 parameter\n",
              c.children.size() - 1, ident, ident);

          return false;
        }
      }

      SymbolTable t = (*tables)[parent];
      std::optional<Symbol> s = t.get(ident, tables);
      if (!s.has_value()) {
        std::print("\x1b[38:5:9mERROR\x1b[0m : Tried to call non function "
                   "variable {} at {}\n",
                   ident, c.children[0].position.to_string());

        return false;
      }
      if (s.value().type == FUNCTION_T)
        if (s.value().subtypes.size() != c.children.size() - 1) {
          std::print(
              "\x1b[38:5:9mERROR\x1b[0m : {} parameter{} passed to {} at "
              "{},  "
              "{} requires exactly {} parameter{} (defined at {})\n",
              c.children.size() - 1, c.children.size() == 2 ? "" : "s", ident,
              c.children[0].position.to_string(), ident,
              s.value().subtypes.size(),
              s.value().subtypes.size() == 1 ? "" : "s",
              s.value().p.to_string());
          return false;
        }
      break;
    }
    case FUNBLOCK:
      if (c.children[0].construct == IDENT) {
        new_parent = get_table_index_from_parent_and_name(tables, parent,
                                                          c.children[0].value);
      }
      break;
    }
    out = check_parameter_number(&c, tables, new_parent) ? out : false;
  }
  return out;

  // int new_parent = parent;
  // if (n->construct == FUNBLOCK) {
  //   if (n->children[0].construct == IDENT) {
  //     new_parent = get_table_index_from_parent_and_name(tables, parent,
  //                                                       n->children[0].value);
  //   }
  //
  // } else if (n->construct == FUNCALL) {
  //   std::string ident = n->children[0].value;
  //
  //   if (ident == "len" or ident == "range" or ident == "list") {
  //     if (n->children.size() == 2)
  //       return true;
  //
  //     std::print("\x1b[38:5:9mERROR\x1b[0m : {} parameters passed to built-in
  //     "
  //                "function {},  "
  //                "{} requires exactly 1 parameter\n",
  //                n->children.size() - 1, ident, ident);
  //
  //     return false;
  //   }
  //
  //   for (auto t = tables.begin(); t != tables.end(); t++)
  //     if (t->symbols.contains(ident)) {
  //       Symbol s = t->symbols.at(ident);
  //       if (s.type != FUNCTION_T) {
  //         std::print("\x1b[38:5:9mERROR\x1b[0m : Tried to call non function "
  //                    "variable {} at {}\n",
  //                    ident, n->children[0].position.to_string());
  //
  //         return false;
  //       }
  //       if (s.subtypes.size() != n->children.size() - 1) {
  //         std::print(
  //             "\x1b[38:5:9mERROR\x1b[0m : {} parameter{} passed to {} at "
  //             "{},  "
  //             "{} requires exactly {} parameter{} (defined at {})\n",
  //             n->children.size() - 1, n->children.size() == 2 ? "" : "s",
  //             ident, n->children[0].position.to_string(), ident,
  //             s.subtypes.size(), s.subtypes.size() == 1 ? "" : "s",
  //             s.p.to_string());
  //         return false;
  //       } else {
  //         return true;
  //       }
  //     }
  //   std::print("\x1b[38:5:9mERROR\x1b[0m : Tried to call undefined function "
  //              "{} at {}\n",
  //              ident, n->children[0].position.to_string());
  //
  //   return false;
  // } else
  //   for (auto i = n->children.begin(); i != n->children.end(); i++)
  //     if (!check_parameter_number(&*i, tables))
  //       return false;
  // return true;
}

bool check_parameter_number(Node *n, std::vector<SymbolTable> *tables) {
  return check_parameter_number(n, tables, 0);
}
