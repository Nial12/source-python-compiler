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
