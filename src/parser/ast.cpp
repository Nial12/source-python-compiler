#include "ast.hpp"
#include "parser.hpp"
#include <cstdio>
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
    }
  }
  return s;
}

std::string Node::to_string() {
  // if (is_terminal) {
  //   return std::format(" {{{} : \"{}\"}} ", escape(TOKEN_TXT[this->construct]),
  //                      escape(this->value));
  // }
  std::string childf;
  for (auto i : this->children) {
    childf.append(i.to_string());
  }
  return std::format("[.{} {}]",
                     escape(object_to_string(this->construct)),
                     childf);
}

// to use on Nodes EXPRn with a rule of type EXPRn -> EXPR(n+1) AEXPR(n+1)
// checks if AEXPR(n+1) leads to ε
bool is_after_empty(Node *n) {
  Node after = n->children[1];
  return !after.children.size();
}

void adoption(Node* n, std::vector<Node> a){
  n->children = a;
  for(auto i : a){
    i.parent = n;
  }
}

// replace a node by it's first child and continue exploration for removal of
// expr chains
void collapse_and_continue(Node *n) {
  n->is_terminal = n->children[0].is_terminal;
  n->construct = n->children[0].construct;
  n->value = n->children[0].value;
  auto a = n->children[0].children;
  adoption(n,a);
  return remove_expr_chain(n);
}

// removes superficial expression chains in the tree
void remove_expr_chain(Node *n) {
  switch (n->construct) {
  case EXPR:
  case EXPR2:
  case EXPR4:
  case EXPR5:
  case EXPR6:
  case EXPR_:
  case EXPR2_:
  case EXPR4_:
  case EXPR5_:
  case EXPR6_: {
    if (!is_after_empty(n)) {
      remove_expr_chain(&n->children[0]);
      return remove_expr_chain(&n->children[1].children[1]);
    }
    return collapse_and_continue(n);
  }

  case EXPR3:
  case EXPR7:
  case EXPR3_:
  case EXPR7_: {
    if (n->children.size() == 2) {
      remove_expr_chain(&n->children[1]);
      return;
    }
    return collapse_and_continue(n);
  }
  default: {
    for (auto i = n->children.begin(); i != n->children.end(); i++) {
      remove_expr_chain(&*i);
    }
  }
  }
}

void swap_operator_place(Node* n){
  printf("nya: %s\n",object_to_string(n->construct).c_str());
  switch (n->construct) {
  case EXPR:
  case EXPR2:
  case EXPR4:
  case EXPR5:
  case EXPR6:
  case EXPR_:
  case EXPR2_:
  case EXPR4_:
  case EXPR5_:
  case EXPR6_: {
    n->is_terminal = true;
    n->construct = n->children[1].children[0].construct;
    n->value = n->children[1].children[0].value;
    auto a = n->children[1].children[1];
    n->children.pop_back();
    n->children.emplace_back(a);
    a.parent = n;

    printf("nya 2: %s :: %s\n",object_to_string(n->construct).c_str(),object_to_string(a.construct).c_str());
    return swap_operator_place(n);
  }

  case EXPR3:
  case EXPR7:
  case EXPR3_:
  case EXPR7_: {
    n->is_terminal = true;
    n->construct = n->children[0].construct;
    n->value = n->children[0].value;
    auto a = n->children[1].children;
    adoption(n,a);
    return swap_operator_place(n);
  }
  default: {
    for (auto i = n->children.begin(); i != n->children.end(); i++) {
      swap_operator_place(&*i);
    }
  }
  }
}

void remove_useless_non_terminal_from_set(Node *n,
                                          std::unordered_set<Object> s) {

  for (uint i = 0; i < n->children.size();) {
    if (!n->children[i].children.size() &&
        (s.contains(n->children[i].construct))) {
      n->children.erase(n->children.begin() + i);
    } else {
      remove_useless_non_terminal_from_set(&n->children[i], s);
      i++;
    }
  }
}

void remove_useless_non_terminal(Node *n) {
  std::unordered_set<Object> s = {
      INTERNAL_S, AINTERNAL, INTERNAL,  EXPR,        AEXPR2,   EXPR2,
      AEXPR3,     EXPR3,     EXPR4,     AEXPR5,      EXPR5,    AEXPR6,
      EXPR6,      AEXPR7,    EXPR7,     EXPR8,       EXPR_,    AEXPR2_,
      EXPR2_,     AEXPR3_,   EXPR3_,    EXPR4_,      AEXPR5_,  EXPR5_,
      AEXPR6_,    EXPR6_,    AEXPR7_,   EXPR7_,      EXPR8_,   PRINTEXP,
      RETEXP,     IFBLOCK,   ELSEBLOCK, FORBLOCK,    BLOCK,    IRR,
      INSTMT,     FUNBLOCK,  NEWLINE_S, ELSEBLOCK_M, EXPR_S,   EXPR_F,
      IDENT_S,    IDENT_F,   BRACKEXPR, BRACKARGS,   IRRPAREN, BRACKARGEXPR,
      AFTERSTR,
  };
  remove_useless_non_terminal_from_set(n, s);
}
