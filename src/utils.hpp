//! @file utils.hpp
#pragma once

//! Indicates either a `Token`, a `NonTerminal` or `END_OF_TOKEN_STREAM`
#include <string>
typedef int Object;

//! checks if a character can be a part of an identifier (matches '\w')
int is_idchar(char c);
std::string object_to_string(Object o);
