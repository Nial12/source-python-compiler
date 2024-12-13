#include "ast.hpp"
#include "parser.hpp"

std::string escape(std::string s) {
  
  for (size_t b = s.find("_"); b != std::string::npos;
       b = s.find("_")) { // std::string::npos is the return value of find when
                          // it does not find anything.
    s.insert(s.begin() + b, '\\');
  }
  return s;
}

std::string Node::to_string() {
  printf("nya: %s\n",object_to_string(construct).c_str());
  if (is_terminal) {
    return std::format(" {{{} : \"{}\"}} ", escape(TOKEN_TXT[this->construct]),
                       escape(this->value));
  }
  std::string childf;
  for (auto i : this->children) {
    childf.append(i.to_string());
  }
  return std::format("[.{} {}]",
                     escape(NONTERMINAL_TXT[this->construct - TOKEN_LAST]),
                     childf);
}

// to use on Nodes EXPRn with a rule of type EXPRn -> EXPR(n+1) AEXPR(n+1)
// checks if AEXPR(n+1) leads to ε
bool is_after_empty(Node *n) {
  Node after = n->children[1];
  return !after.children.size();
}

// replace a node by it's first child and continue exploration for removal of
// expr chains
void collapse_and_continue(Node *n) {
  n->is_terminal = n->children[0].is_terminal;
  n->construct = n->children[0].construct;
  n->value = n->children[0].value;
  auto a = n->children[0].children;
  n->children = a;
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
    n->children[1] = a;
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
    n->children = a;
    return swap_operator_place(n);
  }
  default: {
    for (auto i = n->children.begin(); i != n->children.end(); i++) {
      swap_operator_place(&*i);
    }
  }
  }
}