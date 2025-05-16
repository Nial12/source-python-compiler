#include "../../parser/parser.hpp"
#include "checks.hpp"

#include <print>

Position if_else_dead_code_check(Node *n);

void if_dead_code_check(Node *n) {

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
        if (i + 1 != curr->children.size()) {
          std::print("\x1b[33:5:9mWARNING\x1b[0m : Found unreachable code "
                     "after return {}\n",
                     child->position.to_string());
        }
      } break;

      case IFBLOCK: {
        if (child->children.size() == 3) {
          Position p1 = if_else_dead_code_check(&child->children[1]);
          Position p2 = if_else_dead_code_check(&child->children[2]);

          if (p1 != Position(-2, -2) && p2 != Position(-2, -2)) {
            std::print("\x1b[33:5:9mWARNING\x1b[0m : Found unreachable code "
                       "after if else block {}\n",
                       p2.to_string());
          }
        } else if (child->children.size() == 2) {
          if_dead_code_check(&child->children[1]);
        }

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
}

Position if_else_dead_code_check(Node *n) {
  Position p = Position(-2, -2);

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
        p = child->position;
        if (i + 1 != curr->children.size()) {
          std::print("\x1b[33:5:9mWARNING\x1b[0m : Found unreachable code "
                     "after return {}\n",
                     child->position.to_string());
        }
        return p;
      } break;

      case IFBLOCK: {
        if (child->children.size() == 3) {
          Position p1 = if_else_dead_code_check(&child->children[1]);
          Position p2 = if_else_dead_code_check(&child->children[2]);

          if (p1 != Position(-2, -2) && p2 != Position(-2, -2)) {
            std::print("\x1b[33:5:9mWARNING\x1b[0m : Found unreachable code "
                       "after if else block {}\n",
                       p2.to_string());
          }
        } else if (child->children.size() == 2) {
          if_dead_code_check(&child->children[1]);
        }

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

  return p;
}

bool func_dead_code_check(Node *n) {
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
        if (i + 1 != curr->children.size()) {
          out = false;
          std::print("\x1b[33:5:9mWARNING\x1b[0m : Found unreachable code "
                     "after return {}\n",
                     child->position.to_string());
        }
      } break;

      case IFBLOCK: {
        if (child->children.size() == 3) {
          Position p1 = if_else_dead_code_check(&child->children[1]);
          Position p2 = if_else_dead_code_check(&child->children[2]);

          if (p1 != Position(-2, -2) && p2 != Position(-2, -2) &&
              (i + 1 != curr->children.size())) {
            std::print("\x1b[33:5:9mWARNING\x1b[0m : Found unreachable code "
                       "after if else block {}\n",
                       p2.to_string(), p1.to_string());
            out = false;
          }
        } else if (child->children.size() == 2) {
          if_dead_code_check(&child->children[1]);
        }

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
  Node *child = fun_stack[0];
  for (unsigned int i = 0; i < fun_stack.size(); child = fun_stack[++i]) {
    out &= func_dead_code_check(child);
  }

  return out;
}
