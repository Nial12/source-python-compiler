#pragma once
#include <cstdint>
#include <unordered_map>
#include <vector>

struct CodeTriple {
  CodeTriple(std::vector<uint8_t>);
  std::vector<uint8_t> code;
  std::unordered_map<size_t, size_t> replacement_keys;
  std::unordered_map<size_t, size_t> replacement_indices;

  std::vector<uint8_t> get_final_code(size_t);
  void append(CodeTriple);
};
/*
push ebp
mov ebp, esp
mov eax, [ebp + 8]
mov edx, [ebp + 16]
add eax, edx
pop ebp
ret
*/
