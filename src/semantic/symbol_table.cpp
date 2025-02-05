#include "symbol_table.hpp"
#include "../parser/ast.hpp"

Type evaluate_type(Node *n);

Table::Table(int parent, int number) {
  this->parent = parent;
  this->number = number;
}

std::vector<Table> generate_symbol_table_aux(Node *ast, int parent,
                                             int *count) {
  int par = (*count)++;
  std::vector<Table> out;
  out.push_back(Table(parent, par));
  for (Node n : ast->children) {
    switch (n.construct) {
    ASSIGN: {
      out[0].symbols.emplace(n.children[0].value, evaluate_type(&n.children[1]),
                             0);
      break;
    }
    FUNBLOCK: {

      out[0].symbols.emplace(n.children[0].value, FUNCTION_T,
                             n.children.size() - 2);

      auto tbs = generate_symbol_table_aux(&n.children[n.children.size() - 1],
                                           par, count);
      out.insert(out.end(), tbs.begin(), tbs.end());
      break;
    }
    }
  }

  return out;
}

std::vector<Table> generate_symbol_table(Node *ast) {
  int table_count = 0;
  return generate_symbol_table_aux(&ast->children[0], -1, &table_count);
}
