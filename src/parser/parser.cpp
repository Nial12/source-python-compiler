#include "parser.hpp"
#include <cstdio>
#include <cstdlib>
#include <print>
#include <unordered_map>
#include <vector>

bool is_terminal(Object i) { return i < TOKEN_LAST; }

std::unordered_set<Object> get_first(Rule r) {
  std::unordered_set<Object> out = {};

  if (r.size() <= 1) {
    auto it = FOLLOW_SET.find((NonTerminal)r[0]);
    if (it == FOLLOW_SET.end()) {
      std::print("missing follow set for {}", r[0]);
    }
    out = it->second;
    return out;
  }

  size_t i = 1;
  while (true) {
    if (i == r.size()) {
      auto it = FOLLOW_SET.find((NonTerminal)r[0]);
      if (it == FOLLOW_SET.end()) {
        std::print("missing follow set for {}", r[0]);
      }
      out.insert(it->second.begin(), it->second.end());
      break;
    }

    if (!is_terminal(r[i])) {
      auto it = FIRST_SET.find((NonTerminal)r[i]);
      if (it == FIRST_SET.end()) {
        std::print("missing first set for {}", r[i]);
      }
      out.insert(it->second.begin(), it->second.end());

      auto it2 = NULLABLE.find((NonTerminal)r[i]);
      if (it2 == NULLABLE.end()) {
        std::print("missing follow set for {}", r[i]);
      }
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
  for (auto r : ruleset) {
    Object i = r[0];
    auto fs = get_first(r);
    for (int j = 0; j < r.size(); j++)
      printf(" %d ", r[j]);
    printf(" || ");
    for (const Object f : fs) {
      printf("%d ", f);
      // printf("%d\t", f);
      if (this->t[i - TOKEN_LAST][f].has_value()) {
        std::print("So we messed up the table ...\n");
      }
      this->t[i - TOKEN_LAST][f] = r;
    }
    printf("\n");
  }
}

std::optional<Rule> Table::get(Object i, Object j) {
  return t[i - TOKEN_LAST][j];
}

Node Table::parse(std::vector<Lexeme> input) {
  for (int i = 0; i < TOKEN_LAST; i++) {
    auto u = this->get(51, i);
    if (u.has_value()) {
      Rule r = u.value();
      for (int j = 0; j < r.size(); j++)
        printf(" %d ", r[j]);
    } else {
      printf(" x ");
    }
    printf("|");
  }
  printf("\n");

  std::vector<Object> stack = {FIL};

  Node tree0 = Node(FIL, NULL);

  std::vector<Node *> tree_stack = {&tree0};

  for (size_t i = 0; i < input.size();) {
    // for (size_t u = 0; u < tree_stack.size(); u++)
    std::print("{} -> {}:{}\n", tree_stack.size(), tree_stack[0]->to_string(),
               stack.size());
    Lexeme cur = input[i];
    if (stack.back() < TOKEN_LAST) {
      printf("uwu\n");

      tree_stack.back()->children.emplace_back(cur, tree_stack.back());
      // std::print("\t{}\n", tree_stack.back().to_string());
      stack.pop_back();

      i++;
    } else if (stack.back() == END_OF_RULE) {
      printf("owo\n");

      tree_stack.pop_back();
      stack.pop_back();
    } else {
      printf("UwU\n");

      auto rw = this->get(stack.back(), cur.first);
      if (rw.has_value()) {
        Rule r = rw.value();

        for (int j = 0; j < r.size(); j++)
          printf("%d ", r[j]);
        printf(" <- %d\n", cur.first);
        printf("%d\n", r[0]);

        Node n = Node(r[0], tree_stack.back());
        tree_stack.back()->children.push_back(n);
        tree_stack.push_back(&tree_stack.back()->children.back());
        stack.pop_back();
        stack.push_back(END_OF_RULE);
        printf("%d:", r[0]);
        for (int j = r.size() - 1; j > 0; j--) {
          stack.push_back(r[j]);
          printf("%d;", r[j]);
        }
        printf("\n");
      } else {
        std::print("No rule found\n");
        std::abort();
      }
    }
  }
  return tree0;
}
