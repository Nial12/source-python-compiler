#include "parser.hpp"
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <print>
#include <unordered_map>
#include <vector>

// #define DEBUG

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
    // std::print("{}\n", object_to_string(r[0]));
    auto fs = get_first(r);
#ifdef DEBUG
    for (size_t j = 0; j < r.size(); j++)
      std::print(" {} ", object_to_string(r[j]));
    printf(" || ");
#endif
    for (const Object f : fs) {
#ifdef DEBUG
      std::print("{} ", object_to_string(f));
#endif
      // printf("%d\t", f);
      if (this->t[i - TOKEN_LAST][f].has_value()) {
        std::print("So we messed up the table ...\n");
      }
      this->t[i - TOKEN_LAST][f] = r;
    }
#ifdef DEBUG
    printf("\n");
#endif
  }
}

std::optional<Rule> Table::get(Object i, Object j) {
  return t[i - TOKEN_LAST][j];
}

Node Table::parse(std::vector<Lexeme> input) {

#ifdef DEBUG
  for (int i = 0; i < TOKEN_LAST; i++) {
    std::print(" {} |", object_to_string(i));
  }
  for (int k = TOKEN_LAST; k < NONTERMINAL_LAST; k++) {
    for (int i = 0; i < TOKEN_LAST; i++) {
      auto u = this->get(k, i);
      if (u.has_value()) {
        Rule r = u.value();
        for (size_t j = 0; j < r.size(); j++)
          std::print(" {} ", object_to_string(r[j]));
      } else {
        printf(" x ");
      }
      printf("|");
    }
    printf("\n");
  }
#endif

  std::vector<Object> stack = {FIL};

  Node tree0 = Node(FIL, NULL);

  std::vector<Node *> tree_stack = {&tree0};

  for (size_t i = 0; i < input.size();) {
    // for (size_t u = 0; u < tree_stack.size(); u++)
    // std::print("{} -> {}:{}\n", tree_stack.size(),
    // tree_stack[0]->to_string(),
    //            stack.size());

    if (!stack.size()) {
      std::print("\x1b[38:5:9mERROR\x1b[0m : expected {}, but found "
                 "END_OF_TOKEN_STREAM\n",
                 object_to_string(stack.back()));
      break;
    }

#ifdef DEBUG
    printf("%zu\n", stack.size());
    if ((int)stack.size() > 0) {
      for (size_t v = 0; v < stack.size(); v++)
        std::print("{}+", object_to_string(stack[v]));
      printf("s%zu\n", stack.size());
    }
#endif

    Lexeme cur = input[i];

#ifdef DEBUG
    std::cout << "lexeme read : " << std::get<0>(cur) << " ("
              << std::get<1>(cur) << "), Last of stack : " << stack.back()
              << "\n";
#endif

    if (stack.back() < TOKEN_LAST) {
#ifdef DEBUG
      printf("reduce\n");
#endif
      if (stack.back() != std::get<Token>(cur)) {
        std::print("\x1b[38:5:9mERROR\x1b[0m ({},{}) : expected {}, but found "
                   "{} \"{}\"\n",
                   std::get<Position>(cur).line, std::get<Position>(cur).column,
                   object_to_string(stack.back()),
                   object_to_string(std::get<Token>(cur)),
                   std::get<std::string>(cur));
        // exit(0);
      }

      tree_stack.back()->children.emplace_back(cur, tree_stack.back());
      // std::print("\t{}\n", tree_stack.back().to_string());
      stack.pop_back();

      i++;
    } else if (stack.back() == END_OF_RULE) {
#ifdef DEBUG
      printf("[EOR]\n");
#endif

      tree_stack.pop_back();
      stack.pop_back();
    } else {
#ifdef DEBUG
      printf("explicit\n");
#endif

      auto rw = this->get(stack.back(), std::get<Token>(cur));
      if (rw.has_value()) {
        Rule r = rw.value();

        // for (int j = 0; j < r.size(); j++)
        //   printf("%d ", r[j]);
        // printf(" <- %d\n", cur.first);
        // printf("%d\n", r[0]);

        Node n = Node(r[0], tree_stack.back());
        tree_stack.back()->children.push_back(n);
        tree_stack.push_back(&tree_stack.back()->children.back());
        stack.pop_back();
        stack.push_back(END_OF_RULE);
        // printf("%d:", r[0]);
        for (int j = r.size() - 1; j > 0; j--) {
          stack.push_back(r[j]);
          //   printf("%d;", r[j]);
        }
        // printf("\n");
      } else {
        std::print(
            "\x1b[38:5:9mERROR\x1b[0m ({},{}) : unexpected token {} \"{}\"\n",
            std::get<Position>(cur).line, std::get<Position>(cur).column,
            object_to_string(std::get<Token>(cur)), std::get<std::string>(cur));
        std::abort();
      }
    }
  }

  while (stack.size()) {
    if (stack.back() == END_OF_RULE) {
#ifdef DEBUG
      printf("[EOR]\n");
#endif

      tree_stack.pop_back();
      stack.pop_back();
    } else {
#ifdef DEBUG
      printf("explicit\n");
#endif
      Node n = Node(stack.back(), tree_stack.back());
      tree_stack.back()->children.push_back(n);
      tree_stack.push_back(&tree_stack.back()->children.back());
      stack.pop_back();
      stack.push_back(END_OF_RULE);
    }
  }

  return tree0;
}
