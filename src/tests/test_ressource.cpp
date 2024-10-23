#include "test_ressource.hpp"

bool lexeme_compare(Lexeme lexeme_test, Lexeme lexeme_file,
                    std::vector<std::pair<Lexeme, Lexeme>> v) {
  if (lexeme_test.first == lexeme_file.first &&
      lexeme_test.second == lexeme_file.second) {
    return true;
  } else {
    v.emplace_back(lexeme_test, lexeme_file);
    return false;
  }
}

bool lexeme_vec_compare(std::vector<Lexeme> v_test, std::vector<Lexeme> v_file,
                        std::vector<std::pair<Lexeme, Lexeme>> v_error) {
  bool passed = true;
  for (size_t k; k < v_test.size(); k++) {
    if (!lexeme_compare(v_test[k], v_file[k], v_error)) {
      passed = false;
    }
  }
  return passed;
}
