#include "codegen.hpp"
#include "../parser/ast.hpp"
#include "../parser/parser.hpp"
#include "../semantic/symbol_table.hpp"
#include <cstdint>
#include <cstdio>
#include <cstdlib>

CodeTriple::CodeTriple(std::vector<uint8_t> code) { this->code = code; }
CodeTriple::CodeTriple() {}

std::vector<uint8_t> CodeTriple::get_final_code(size_t offset) {
  std::vector<uint8_t> out;
  out.reserve(this->code.size());

  for (size_t i = 0; i < code.size(); i++) {
    if (this->replacement_keys.contains(i)) {
      size_t raddr =
          this->replacement_indices[this->replacement_keys[i]] + offset;
      for (size_t j = 0; j < 8; j++) {
        out.push_back(*(((uint8_t *)&raddr) + j));
      }
    } else
      out.push_back(code[i]);
  }

  return out;
}

void CodeTriple::append(CodeTriple rhs) {
  for (std::pair<size_t, size_t> i : rhs.replacement_keys) {
    this->replacement_keys.emplace(i.first + this->code.size(), i.second);
  }
  for (std::pair<size_t, size_t> i : rhs.replacement_indices) {
    this->replacement_indices.emplace(i.first, i.second + this->code.size());
  }
  this->code.insert(this->code.end(), rhs.code.begin(), rhs.code.end());
}

std::vector<uint8_t> FUNCTION_PROLOGUE = {
    0x55,            // push rbp
    0x48, 0x89, 0xE5 // mov rbp, rsp
};

std::vector<uint8_t> FUNCTION_EPILOGUE = {
    0x5D, // pop rbp
    0xC3  // ret
};

CodeTriple gen_code(Node *ast, std::vector<SymbolTable> *tables) {
  CodeTriple out;
  switch (ast->construct) {
  case ROOT:
  case FIL:
    for (auto a : ast->children)
      out.append(gen_code(&a, tables));
  case RETURN:
    // out.append()
    // TODO: actually return a value
    out.append(CodeTriple(FUNCTION_EPILOGUE));
  case FUNBLOCK: {
  }

  default:
    printf("!!!!!!!!!!!!!!!!!!!!!!!!!!!%i\n", ast->construct);
    exit(-1);
  }
}
