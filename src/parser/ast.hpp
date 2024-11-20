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

  std::string to_string() {
    if (is_terminal) {
      return std::format(" {} ", TOKEN_TXT[this->construct]);
    }
    std::string childf;
    for (auto i : this->children) {
      childf.append(i.to_string());
    }
    return std::format("[.{} {}]", this->construct, childf);
  }
};
