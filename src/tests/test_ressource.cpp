#include "test_ressource.hpp"
#include "test.hpp"
#include <cstdio>

bool lexeme_compare(Lexeme lexeme_test, Lexeme lexeme_file,
                    std::vector<std::pair<Lexeme, Lexeme>> *v) {
  if (lexeme_test.first == lexeme_file.first &&
      lexeme_test.second == lexeme_file.second) {
    return true;
  } else {
    v->emplace_back(lexeme_test, lexeme_file);
    return false;
  }
}

bool lexeme_vec_compare(std::vector<Lexeme> v_test, std::vector<Lexeme> v_file,
                        std::vector<std::pair<Lexeme, Lexeme>> *v_error) {
  bool passed = true;
  while (v_test.size() != v_file.size()) {
    if (v_test.size() < v_file.size()) {
      v_test.emplace_back(SIZE_MISMATCH, "");
    } else {
      v_file.emplace_back(SIZE_MISMATCH, "");
    }
  }
  for (size_t k = 0; k < v_test.size(); k++) {
    if (!lexeme_compare(v_test[k], v_file[k], v_error)) {
      passed = false;
    }
  }
  return passed;
}

void lexeme_vec_error(std::vector<std::pair<Lexeme, Lexeme>> v_error) {
  for (size_t k = 0; k < v_error.size(); k++) {
    printf("\033[38;5;91mGiven : (%s, %s) is different from generated : (%s, "
           "%s)\033[0m\n",
           TOKEN_TXT[v_error[k].first.first].c_str(),
           v_error[k].first.second.c_str(),
           TOKEN_TXT[v_error[k].second.first].c_str(),
           v_error[k].second.second.c_str());
  }
}

void test_ending(std::string file, std::vector<Lexeme> v_test,
                 std::vector<Lexeme> lexemes) {
  std::vector<std::pair<Lexeme, Lexeme>> out;
  printf("Test %s: ", file.c_str());
  if (lexeme_vec_compare(lexemes, v_test, &out)) {
    printf("\033[38;5;34mPASSED\033[0m\n");
  } else {
    printf("\033[38;5;91mFAILED\033[0m\n");
    lexeme_vec_error(out);
  }
}

void test() {
  test_array();
  test_blocks();
  test_comp();
  test_for();
  test_func();
  test_if();
  test_invalid_escape_sequence();
  test_keyword();
  test_letters_in_digit();
  test_operators();
  test_strings();
  test_leading_zeros();
  test_comment();
}
