//! @test_ressource.hpp
#pragma once

#include "../lexer/lexer.hpp"

//! This function compares two lexemes, it returns true if they are identical
//! and false if not. If the lexemes are different a pair containing them is
//! added to the vector `v_error`
bool lexeme_compare(Lexeme lexeme_test, Lexeme lexeme_file,
                    std::vector<std::pair<Lexeme, Lexeme>> v_error);

//! This function compares two vectors of lexemes. It uses the function
//! `lexeme_compare` to compare the vectors' lexemes two by two, if they all are
//! identical it return true if not false. If the vectors have different sizes,
//! lexemes `<SIZE_MISMATCH, "">` are added at the end of the shorter one until
//! they have the same size. If two lexemes are found to be different they are
//! added at the end of `v_error`.
bool lexeme_vec_compare(std::vector<Lexeme> v_test, std::vector<Lexeme> v_file,
                        std::vector<std::pair<Lexeme, Lexeme>> v_error);

//! This function prints in the terminal the lexemes in `v_error`, the first on
//! is the expected one and the second one is the generated one.
void lexeme_vec_error(std::vector<std::pair<Lexeme, Lexeme>> v_error);

//! This function compares `v_test` and `v_expected`, `v_test` is supposed to
//! come from a file named `<file>.spy`
void test_ending(std::string file, std::vector<Lexeme> v_test,
                 std::vector<Lexeme> v_expected);

//! This function launchs all our tests.
void test();
