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
  Position position;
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
    this->construct = std::get<Token>(lex);
    this->value = std::get<std::string>(lex);
    this->position = std::get<Position>(lex);
    this->parent = parent;
    this->children = {};
  };

  std::string to_string();
};

void remove_expr_chain(Node *);