#pragma once

#include "../lexer/lexer.hpp"
#include "../utils.hpp"
#include <format>
#include <string>
#include <vector>

struct Node {
  bool is_terminal;
  int construct;
  std::string value;
  Node *parent;
  std::vector<Node> children;

  Node(Object constr, Node *parent) {
    this->is_terminal = false;
    this->construct = constr;
    this->parent = parent;
    this->children = {};
  };
  Node(Lexeme lex, Node *parent) {
    this->is_terminal = true;
    this->construct = lex.first;
    this->value = lex.second;
    this->parent = parent;
    this->children = {};
  };

  std::string to_string();
};

void remove_expr_chain(Node*);