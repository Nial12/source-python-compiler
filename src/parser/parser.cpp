#include "parser.hpp"
#include <unordered_map>
#include <vector>

bool is_terminal(Object i) { return i < TOKEN_LAST; }

std::unordered_set<Object> get_first(Rule r) {
  std::unordered_set<Object> out = {};

  if (r.size() <= 1) {
    auto it = FOLLOW_SET.find((NonTerminal)r[0]);
    out = it->second;
    return out;
  }

  size_t i = 0;
  while (true) {
    if (i == r.size()) {
      auto it = FOLLOW_SET.find((NonTerminal)r[0]);
      out.insert(it->second.begin(), it->second.end());
      break;
    }

    if (!is_terminal(r[i])) {
      auto it = FIRST_SET.find((NonTerminal)r[i]);
      out.insert(it->second.begin(), it->second.end());

      auto it2 = NULLABLE.find((NonTerminal)r[i]);
      if (!it2->second)
        break;

      i++;
    } else {
      out.insert(r[i]);
      break;
    }
  }

  return out;
}

Table::Table(std::vector<Rule> ruleset) {
  for (auto &r : ruleset) {
    Object i = r[0];
    auto fs = get_first(r);
    for (const Object &f : fs) {
      t[i - TOKEN_LAST][f] = r;
    }
  }
}

Rule Table::get(Object i, Object j) { return t[i - TOKEN_LAST][j]; }

Node Table::parse(std::vector<Lexeme> input) {
  std::vector<Object> stack = {FIL};

  std::vector<Node> tree_stack = {Node(FIL, NULL)};

  for (size_t i = 0; i < input.size();) {
    Lexeme cur = input[i];
    if (stack.back() < TOKEN_LAST) {
      Node n = Node(cur, &tree_stack.back());
      tree_stack.back().children->push_back(n);

      i++;
    } else if (stack.back() == END_OF_RULE) {

      tree_stack.pop_back();
      stack.pop_back();
    } else {

      Rule r = this->get(stack.back(), cur.first);
      if (true /*let's assume the rule exists*/) {
        tree_stack.push_back(Node(r[0], &tree_stack.back()));
        stack.pop_back();
        for (int j = r.size() - 1; j > 0; j--) {
          stack.push_back(r[j]);
        }
        stack.push_back(END_OF_RULE);
      }
    }
  }
  return tree_stack[0];
}
