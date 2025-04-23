#include "checks.hpp"
#include <print>

bool check_zero_division(Node *n) {
  if (n->construct == DIV) {
    if (n->children[1].construct == INT) {
      if (!n->children[1].value.compare("0")) {
        std::print("\x1b[38:5:9mERROR\x1b[0m : Division by zero at {}\n",
                   n->children[1].position.to_string());
        return false;
      }
    }
    return check_zero_division(&n->children[0]);
  } else {
    for (auto i = n->children.begin(); i != n->children.end(); i++) {
      if (!check_zero_division(&*i))
        return false;
    }
    return true;
  }
}
