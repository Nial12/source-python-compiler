#include "checks.hpp"
#include <print>

bool check_list_range(Node *n) {

  bool out = true;

  for (Node c : n->children) {
    if (c.construct == FUNCALL) {
      if (c.children[0].value == "list") {
        if (c.children[1].construct == FUNCALL &&
            c.children[1].children[0].value == "range") {
          out = check_list_range(&c.children[1]) ? out : false;
          continue;
        } else {
          std::print(
              "\x1b[38:5:9mERROR\x1b[0m ({}, {}) : call to built-in function "
              "\"list\" can only be used in a \"list(range(e))\" construct\n",
              c.children[0].position.line, c.children[0].position.column);
          out = false;
        }

      } else if (c.children[0].value == "range") {
        std::print(
            "\x1b[38:5:9mERROR\x1b[0m ({}, {}) : call to built-in function "
            "\"range\" can only be used in a \"list(range(e))\" construct\n",
            c.children[0].position.line, c.children[0].position.column);
        out = false;
      }
    }
    out = check_list_range(&c) ? out : false;
  }
  return out;
}
