#include "ast.hpp"
#include "parser.hpp"
#include <cstddef>
#include <cstdio>
#include <format>
#include <ostream>
#include <print>
#include <sys/types.h>

std::string escape(std::string s) {
  for (size_t i = 0; i < s.size(); i++) {
    if (s[i] == '_') {
      s.insert(s.begin() + i, '\\');
      i++;
    } else if (s[i] == '<' || s[i] == '>') {
      s.insert(s.begin() + i + 1, '$');
      s.insert(s.begin() + i, '$');
      i += 2;
    } else if (s[i] == '>') {
      s.insert(s.begin() + i + 1, '$');
      s.insert(s.begin() + i, '$');
      i += 2;
    } else if (s[i] == '\n') {
      s.insert(s.begin() + i, '$');
      s.insert(s.begin() + i + 1, 'N');
      s.insert(s.begin() + i + 2, 'E');
      s.insert(s.begin() + i + 3, 'W');
      s.insert(s.begin() + i + 4, 'L');
      s.insert(s.begin() + i + 5, 'I');
      s.insert(s.begin() + i + 6, 'N');
      s.insert(s.begin() + i + 7, 'E');
      s.insert(s.begin() + i + 8, '$');
      s.erase(s.begin() + i + 9);
      i += 8;
    }
  }
  return s;
}

std::string Node::to_string() {
  // if (is_terminal) {
  //   return std::format(" {{{} : \"{}\"}} ",
  //   escape(TOKEN_TXT[this->construct]),
  //                      escape(this->value));
  // }
  std::string childf;
  for (auto i : this->children) {
    childf.append(i.to_string());
  }

  std::string formatted_value = "";
  if (!this->value.empty()) {
    formatted_value = std::format(" : \"{}\"", escape(this->value));
  }

  return std::format("[.{{{}{}}} {}]",
                     escape(object_to_string(this->construct)), formatted_value,
                     childf);
}

// to use on Nodes EXPRn with a rule of type EXPRn -> EXPR(n+1) AEXPR(n+1)
// checks if AEXPR(n+1) leads to ε
bool is_after_empty(Node *n) {
  Node after = n->children[1];
  return !after.children.size();
}

void adoption(Node *n, std::vector<Node> a) {
  n->children = a;
  for (auto i : a) {
    i.parent = n;
  }
}

// replace a node by it's first child and continue exploration
void collapse_and_continue(Node *n, void fct(Node *)) {
  n->is_terminal = n->children[0].is_terminal;
  n->construct = n->children[0].construct;
  n->value = n->children[0].value;
  auto a = n->children[0].children;
  adoption(n, a);
  return fct(n);
}

// removes superficial expression chains in the tree
void remove_expr_chain(Node *n) {
  switch (n->construct) {
  case EXPR0:
  case EXPR:
  case EXPR2:
  case EXPR4:
  case EXPR5:
  case EXPR6: {
    if (!is_after_empty(n)) {
      remove_expr_chain(&n->children[0]);
      return remove_expr_chain(&n->children[1].children[1]);
    }
    return collapse_and_continue(n, remove_expr_chain);
  }

  case EXPR3:
  case EXPR7: {
    if (n->children.size() == 2) {
      remove_expr_chain(&n->children[1]);
      return;
    }
    return collapse_and_continue(n, remove_expr_chain);
  }
  default: {
    for (auto i = n->children.begin(); i != n->children.end(); i++) {
      remove_expr_chain(&*i);
    }
  }
  }
}

void swap_operator_place(Node *n) {
  switch (n->construct) {
  case EXPR0:
  case EXPR:
  case EXPR2:
  case EXPR4:
  case EXPR5:
  case EXPR6: {
    n->is_terminal = true;
    n->construct = n->children[1].children[0].construct;
    n->value = n->children[1].children[0].value;
    auto a = n->children[1].children[1];
    n->children.pop_back();
    n->children.emplace_back(a);
    a.parent = n;
    return swap_operator_place(n);
  }

  case EXPR3:
  case EXPR7: {
    swap_operator_place(&n->children[1]);
    n->is_terminal = true;
    n->construct = n->children[0].construct;
    n->value = n->children[0].value;
    n->children.erase(n->children.begin());
    return;
  }
  default: {
    for (auto i = n->children.begin(); i != n->children.end(); i++) {
      swap_operator_place(&*i);
    }
  }
  }
}

void remove_useless_nodes_from_set(Node *n, std::unordered_set<Object> s) {

  for (uint i = 0; i < n->children.size();) {
    remove_useless_nodes_from_set(&n->children[i], s);
    if (!n->children[i].children.size() &&
        (s.contains(n->children[i].construct))) {
      n->children.erase(n->children.begin() + i);
    } else {
      i++;
    }
  }
}

void remove_useless_nodes(Node *n) {
  std::unordered_set<Object> s = {
      INTERNAL_S, AINTERNAL, INTERNAL, EXPR0,     AEXPR,       EXPR,
      AEXPR2,     EXPR2,     AEXPR3,   EXPR3,     EXPR4,       AEXPR5,
      EXPR5,      AEXPR6,    EXPR6,    AEXPR7,    EXPR7,       EXPR8,
      PRINTEXP,   RETEXP,    IFBLOCK,  ELSEBLOCK, FORBLOCK,    BLOCK,
      IRR,        INSTMT,    FUNBLOCK, NEWLINE_S, ELSEBLOCK_M, EXPR_S,
      EXPR_F,     IDENT_S,   IDENT_F,  BRACKEXPR, BRACKARGS,   AFTERSTR,

      COMMA,      NEWLINE,
  };
  remove_useless_nodes_from_set(n, s);
}

void remove_instmt(Node *n) {
  switch (n->construct) {
  case INSTMT: {
    if (n->children.size() == 1) {
      return collapse_and_continue(n, remove_instmt);
    }
    if (n->children[1].children.size() == 2) {
      n->is_terminal = n->children[1].children[0].is_terminal;
      n->construct = n->children[1].children[0].construct;
      n->position = n->children[1].children[0].position;
      n->value = n->children[1].children[0].value;

      auto a = n->children[1].children[1];
      n->children.pop_back();
      n->children.emplace_back(a);
      a.parent = n;

      return remove_instmt(n);
    }
  }

  default: {
    for (auto i = n->children.begin(); i != n->children.end(); i++) {
      remove_instmt(&*i);
    }
  }
  }
}

void remove_printexp_retexp(Node *n) {
  switch (n->construct) {
  case RETEXP:
  case PRINTEXP: {
    n->is_terminal = n->children[0].is_terminal;
    n->construct = n->children[0].construct;
    n->position = n->children[0].position;
    n->value = n->children[0].value;

    n->children.erase(n->children.begin());

    return remove_printexp_retexp(n);
  }

  default: {
    for (auto i = n->children.begin(); i != n->children.end(); i++) {
      remove_printexp_retexp(&*i);
    }
  }
  }
}

void adopt_grandchildren_kill_parent(Node *grandparent, size_t parent_index) {
  Node parent = grandparent->children[parent_index];
  for (size_t i = 0; i < parent.children.size(); i++) {
    Node grandchild = parent.children[i];
    grandparent->children.insert(
        grandparent->children.begin() + parent_index + i + 1, grandchild);
    grandchild.parent = grandparent;
  }
  grandparent->children.erase(grandparent->children.begin() + parent_index);
}

void flatten_list(Node *n) {
  if (n->construct == EXPR_F) {
    for (size_t i = 0; i < n->children.size(); i++) {
      if (n->children[i].construct == EXPR_S) {
        adopt_grandchildren_kill_parent(n, i--);
      }
    }
  }

  for (size_t i = 0; i < n->children.size(); i++) {
    flatten_list(&n->children[i]);
  }
}

void flatten_statement(Node *n) {
  std::unordered_set<Object> s = {
      INTERNAL_S, INTERNAL, AINTERNAL, IDENT_S, IDENT_F,
  };
  flatten_statement_from_set(n, s);
}

void flatten_statement_from_set(Node *n, std::unordered_set<Object> s) {
  for (size_t i = 0; i < n->children.size(); i++) {
    if (s.contains(n->children[i].construct)) {
      adopt_grandchildren_kill_parent(n, i--);
    }
  }

  for (size_t i = 0; i < n->children.size(); i++) {
    flatten_statement_from_set(&n->children[i], s);
  }
}

void specify_expr8(Node *n) {
  if (n->construct == EXPR8) {
    switch (n->children[0].construct) {

    case LBRACK:
      n->construct = LIST;
      break;

    case IDENT:
    case STR:
      if (n->children.size() != 1) {
        if (n->children[1].children[0].construct == LPAREN) {
          n->construct = FUNCALL;
        } else { // case where n->children[1].children[0].construct == LBRACK
          n->construct = INDEXATION;
        }
      }
      break;
    case LPAREN:
      if (n->children.back().construct == BRACKEXPR) {
        n->construct = INDEXATION;
      }
      break;
    }
  } else if (n->construct == INSTMT) {
    if (n->children.size() == 2) {
      if (n->children[1].children[0].children[0].construct == LPAREN) {
        n->construct = FUNCALL;
      } else { // case where n->children[1].children[0].children[0].construct ==
               // LBRACK
        n->construct = INDEXATION;
      }
    }
  }

  for (size_t i = 0; i < n->children.size(); i++) {
    specify_expr8(&n->children[i]);
  }
}

void clean_expr8(Node *n) {
  std::unordered_set<Object> s = {
      EXPR8,     IRR,    LPAREN,   RPAREN,      LBRACK,    RBRACK, BRACKEXPR,
      BRACKARGS, EXPR_F, AFTERSTR, IF,          ELSE,      COLON,  BLOCK,
      BEGIN,     END,    FOR,      ELSEBLOCK_M, ELSEBLOCK, IN,     DEF,
  };
  flatten_statement_from_set(n, s);
}

void clean_if(Node *n) {
  for (size_t i = 0; i < n->children.size(); i++) {
    if (n->construct == INTERNAL) {
      if (n->children[0].construct == IFBLOCK) {
        n->children[1].parent = &n->children[0];
        n->children[0].children.push_back(n->children[1]);
        n->children.erase(n->children.begin() + i + 1);
      }
    }
  }

  for (size_t i = 0; i < n->children.size(); i++) {
    clean_if(&n->children[i]);
  }
}

void parent_check(Node *n) {
  if (n->parent != NULL) {
    std::print("{} \n", n->parent->position.to_string());
  }
  std::print("children nb = {}\n", n->children.size());
  if (n->children.size() > 0) {
    Node *n2 = &n->children[0];
    std::print("aaaaaaaaaaa\n");
    for (unsigned int i = 0; i < n->children.size(); n2 = &n->children[++i]) {
      std::print("bbbbbbbbbbbbbbb\n");
      parent_check(n2);
    }
  }
}

void from_tree_to_ast(Node *n) {
  std::print("0\n");
  parent_check(n);
  remove_expr_chain(n);
  std::print("1\n");
  swap_operator_place(n);
  std::print("2\n");
  clean_if(n);
  std::print("3\n");
  remove_useless_nodes(n);
  std::print("4\n");
  remove_instmt(n);
  std::print("5\n");
  remove_printexp_retexp(n);
  std::print("6\n");
  flatten_list(n);
  std::print("7\n");
  flatten_statement(n);
  std::print("8\n");
  specify_expr8(n);
  std::print("9\n");
  clean_expr8(n);
  std::print("10\n");

  n->construct = ROOT;
}
