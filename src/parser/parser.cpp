#include "parser.hpp"
#include <unordered_set>
#include <vector>

bool is_terminal(Object i) { return i < TOKEN_LAST; }

std::unordered_set<Object> get_firsts(std::vector<Rule> &ruleset, Object obj) {
  std::unordered_set<Object> t;
  if (is_terminal(obj)) {
    t.emplace(obj);
    return t;
  }

  for (Rule &r : ruleset) {
    if (r[0] == obj) {
      if (r.size() > 1) {
        auto n = get_firsts(ruleset, r[1]);
        t.insert(n.begin(), n.end());

        size_t i = 2;
        while (n.contains(EMPTY_WORD)) {
          if (r.size() > i) {
            n = get_firsts(ruleset, r[i]);
            t.insert(n.begin(), n.end());
          } else {
            t.emplace(EMPTY_WORD);
            break;
          }
          i++;
        }
      } else {
        // this means it produces epsilon
        t.emplace(EMPTY_WORD);
      }
    }
  }

  return t;
}
