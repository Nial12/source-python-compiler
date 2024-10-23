#pragma once

#include "../lexer/lexer.hpp"

bool lexeme_compare(Lexeme lexeme_test, Lexeme lexeme_file,
                    std::vector<std::pair<Lexeme, Lexeme>> v);

bool lexeme_vec_compare(std::vector<Lexeme> v_test, std::vector<Lexeme> v_file,
                        std::vector<std::pair<Lexeme, Lexeme>> v_error);
