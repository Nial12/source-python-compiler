#include "checks.hpp"

void check_list_range(Node *n) {

  for (Node c : n->children) {
    if (c.construct == FUNCALL) {
      if (c.value == "range")

        ;
    }
    check_list_range(&c);
  }
}
