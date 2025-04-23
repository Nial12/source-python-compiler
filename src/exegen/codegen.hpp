#pragma once
#include "../parser/ast.hpp"
#include "../parser/parser.hpp"
#include "../semantic/symbol_table.hpp"
#include <cstddef>
#include <cstdint>
#include <unordered_map>
#include <vector>

struct CodeTriple {
  CodeTriple();
  CodeTriple(std::vector<uint8_t>);
  std::vector<uint8_t> code;
  std::unordered_map<size_t, size_t> replacement_keys;
  std::unordered_map<size_t, size_t> replacement_indices;

  std::vector<uint8_t> get_final_code(size_t);
  void append(CodeTriple);
};

extern size_t STATIC_KEYS;

CodeTriple gen_code(Node *ast, std::vector<SymbolTable> *tables,
                    int current_table_index);
/*
push rbp
mov rbp, rsp
mov [rbp + 8], rbp ; return value
mov rdx, [rbp + 24] ; first arg
mov rdx, [rbp + 40] ; second arg
add rax, rdx
pop rbp
ret
*/
