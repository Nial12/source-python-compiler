#include "checks.hpp"

#include <print>

bool check_dead_code(Node *n) {
  bool out = true;

  std::vector<Node *> node_stack;
  std::vector<Node *> fun_stack;

  Node *curr = n;
  while (curr != NULL) {
    for (unsigned int i = 0; i < curr->children.size(); i++) {
      Node *child = &curr->children[i];
      switch (child->construct) {
      case FUNBLOCK: {
        fun_stack.push_back(child);
      } break;
      case RETURN: {
        out = false;
        std::print(
            "\x1b[38:5:9mERROR\x1b[0m : Found return outside a function {}\n",
            child->position.to_string());
      } break;

      default: {
        node_stack.push_back(child);
      } break;
      }
    }

    if (node_stack.size()) {
      curr = node_stack[node_stack.size() - 1];
      node_stack.pop_back();
    } else {
      curr = NULL;
    }
  }

  return out;
}
