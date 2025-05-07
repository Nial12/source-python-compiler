#include "codegen.hpp"
#include "elf.hpp"
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <numeric>
#include <print>
#include <stdint.h>
#include <vector>

// #define DEBUG

CodeTriple::CodeTriple(std::vector<uint8_t> code) { this->code = code; }
CodeTriple::CodeTriple() {}

std::vector<uint8_t> CodeTriple::get_final_code(size_t offset) {
  std::vector<uint8_t> out;
  out.reserve(this->code.size());

  for (size_t i = 0; i < code.size(); i++) {
    if (this->replacement_keys.contains(i)) {
      size_t raddr =
          this->replacement_indices[this->replacement_keys[i]] + offset;
      // std::println("{:x}",
      //              this->replacement_indices[this->replacement_keys[i]]);
      // std::println("{:x}", offset);
      // std::println("{:x}", raddr);
      for (size_t j = 0; j < 8; j++) {
        // std::println("  {:x}", *(((uint8_t *)&raddr) + j));
        out.push_back(*(((uint8_t *)&raddr) + j));
        i++;
      }
      i--;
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

std::vector<uint8_t> RETURN_LAST_VAR = {
    0x48, 0x89, 0x45, 0x10, // mov [rbp+16], rax
    0x48, 0x89, 0x5d, 0x08  // mov [rbp+8], rbx
};

std::vector<uint8_t> JUMP_STARTER = {
    0xFF, 0x25, 0x00, 0x00, 0x00, 0x00 // jmp QWORD PTR [rip+0]
};
std::vector<uint8_t> EMPTY_ADDRESS = {0x00, 0x00, 0x00, 0x00,
                                      0x00, 0x00, 0x00, 0x00};
std::vector<uint8_t> CALL_STARTER = {0xFF, 0x15, 0x00,
                                     0x00, 0x00, 0x00}; // call [rip+0]
std::vector<uint8_t> PUSH_RAX = {0x50};                 // push rax
std::vector<uint8_t> PUSH_RBX = {0x53};                 // push rbx
std::vector<uint8_t> POP_RAX = {0x58};                  // pop rax
std::vector<uint8_t> POP_RBX = {0x5B};                  // pop rbx
std::vector<uint8_t> MOV_RAX_RIP = {
    0x48, 0x8B, 0x05, 0x02, 0x00, 0x00, 0x00, // mov rax,[rip+2]
    0xEB, 0x08                                // jmp short 0x8
};
std::vector<uint8_t> MOV_RBX_RIP = {
    0x48, 0x8B, 0x1D, 0x02, 0x00, 0x00, 0x00, // mov rbx,[rip+2]
    0xEB, 0x08                                // jmp short 0x8

};

#define CALL_ADDRESS(addr)                                                     \
  {0xFF,                                                                       \
   0x15,                                                                       \
   0x05,                                                                       \
   0x00,                                                                       \
   0x00,                                                                       \
   0x00,                                                                       \
   0xe9,                                                                       \
   0x08,                                                                       \
   0x00,                                                                       \
   0x00,                                                                       \
   0x00,                                                                       \
   (uint8_t)(addr),                                                            \
   (uint8_t)((addr) >> 8),                                                     \
   (uint8_t)((addr) >> 16),                                                    \
   (uint8_t)((addr) >> 24),                                                    \
   (uint8_t)((addr) >> 32),                                                    \
   (uint8_t)((addr) >> 40),                                                    \
   (uint8_t)((addr) >> 48),                                                    \
   (uint8_t)((addr) >> 56)}

#define TYPE_INT (0x01)
#define TYPE_BOOL (0x02)
#define TYPE_STRING (0x08)
#define TYPE_ARRAY (0x10)
#define TYPE_NONE (0x20)
#define MOV_RAX_TYPE(type) {0x48, 0xC7, 0xC0, type, 0x00, 0x00, 0x00}

#define MOV_RDI_VAL(val)                                                       \
  {0x48,                                                                       \
   0xBF,                                                                       \
   (uint8_t)(val),                                                             \
   (uint8_t)((val) >> 8),                                                      \
   (uint8_t)((val) >> 16),                                                     \
   (uint8_t)((val) >> 24),                                                     \
   (uint8_t)((val) >> 32),                                                     \
   (uint8_t)((val) >> 40),                                                     \
   (uint8_t)((val) >> 48),                                                     \
   (uint8_t)((val) >> 56) /*movabs rdi,0x...*/}

#define MOV_RCX_PTR_VAL(val)                                                   \
  {0x48,                                                                       \
   0xBB,                                                                       \
   (uint8_t)(val),                                                             \
   (uint8_t)((val) >> 8),                                                      \
   (uint8_t)((val) >> 16),                                                     \
   (uint8_t)((val) >> 24),                                                     \
   (uint8_t)((val) >> 32),                                                     \
   (uint8_t)((val) >> 40),                                                     \
   (uint8_t)((val) >> 48),                                                     \
   (uint8_t)((val) >> 56), /*movabs rbx,0x...*/                                \
   0x48,                                                                       \
   0x89,                                                                       \
   0x19 /*mov [rax],rbx*/}

#define MOV_RCX_PTR_BYTE(byte)                                                 \
  {0x48, 0xC7, 0x01, byte, 0x00, 0x00, 0x00} // mov QWORD PTR [rcx],byte

#define MOV_RCX_RBP_DEC(decal)                                                 \
  {0x48,                                                                       \
   0x89,                                                                       \
   0xE8,                                                                       \
   0x48,                                                                       \
   0x05, /*mov rax,rbp*/                                                       \
   (uint8_t)(decal),                                                           \
   (uint8_t)((decal) >> 8),                                                    \
   (uint8_t)((decal) >> 16),                                                   \
   (uint8_t)((decal) >> 24), /*add rax,decal*/                                 \
   0x48,                                                                       \
   0x8B,                                                                       \
   0x08 /*mov rax,QWORD PTR [rax]*/}

std::vector<uint8_t> EXIT_0 = {
    0x48, 0xC7, 0xC0, 0x3C, 0x00, 0x00, 0x00, // mov rax, 60
    0x48, 0xC7, 0xC7, 0x00, 0x00, 0x00, 0x00, // mov rdi, 0
    0x0F, 0x05                                // syscall
};

std::vector<uint8_t> EXE_PROLOGUE = {
    0x48, 0x89, 0xE5 // mov rbp, rsp
};

std::vector<uint8_t> MALLOC_IMPL = {
    // Cf randd/malloc.c for implementation. Call with SysV ABI
    // +0 -> init
    // +0x22 -> memcpy
    // +0x34 -> malloc
    // +0x10c -> free
    0x31, 0xC0, 0x31, 0xD2, 0x48, 0xC7, 0xC0, 0x0C, 0x00, 0x00, 0x00, 0x48,
    0x89, 0xD7, 0x0F, 0x05, 0x48, 0x89, 0xC0, 0x48, 0x89, 0x05, 0x3B, 0x01,
    0x00, 0x00, 0x48, 0x89, 0x05, 0x2C, 0x01, 0x00, 0x00, 0xC3, 0x31, 0xC0,
    0x39, 0xC2, 0x7E, 0x0B, 0x8A, 0x0C, 0x06, 0x88, 0x0C, 0x07, 0x48, 0xFF,
    0xC0, 0xEB, 0xF1, 0xC3, 0x8D, 0x47, 0xFF, 0xB9, 0x00, 0x04, 0x00, 0x00,
    0x53, 0x99, 0xF7, 0xF9, 0x41, 0x90, 0x45, 0x8D, 0x50, 0x01, 0x8B, 0x3D,
    0xF9, 0x00, 0x00, 0x00, 0x48, 0x8B, 0x35, 0xFA, 0x00, 0x00, 0x00, 0x31,
    0xC0, 0x31, 0xC9, 0x39, 0xC7, 0x7E, 0x37, 0x4C, 0x8B, 0x1C, 0x06, 0x31,
    0xD2, 0x49, 0x0F, 0xA3, 0xD3, 0x72, 0x19, 0x8D, 0x59, 0x01, 0x41, 0x39,
    0xC8, 0x75, 0x15, 0xC1, 0xE0, 0x06, 0x44, 0x29, 0xD2, 0x8D, 0x54, 0x02,
    0x01, 0x83, 0xFA, 0xFF, 0x74, 0x14, 0xEB, 0x7C, 0x31, 0xC9, 0xEB, 0x02,
    0x89, 0xD9, 0xFF, 0xC2, 0x83, 0xFA, 0x40, 0x75, 0xD4, 0x48, 0xFF, 0xC0,
    0xEB, 0xC5, 0x48, 0x63, 0xC7, 0x48, 0x8D, 0x84, 0x06, 0x40, 0x00, 0x01,
    0x00, 0x00, 0x48, 0xC7, 0xC0, 0x0C, 0x00, 0x00, 0x00, 0x48, 0x89, 0xC7,
    0x0F, 0x05, 0x49, 0x89, 0xC1, 0x48, 0x8D, 0x86, 0x00, 0x00, 0x01, 0x00,
    0x89, 0xFA, 0x48, 0x97, 0xE8, 0x65, 0xFF, 0xFF, 0xFF, 0x48, 0x63, 0x35,
    0x82, 0x00, 0x00, 0x00, 0x48, 0x8B, 0x15, 0x83, 0x00, 0x00, 0x00, 0x31,
    0xC9, 0x48, 0x89, 0xF0, 0x48, 0x01, 0xD6, 0x48, 0x83, 0x24, 0x0E, 0x00,
    0x48, 0xFF, 0xC1, 0x48, 0x83, 0xF9, 0x08, 0x75, 0xF1, 0x48, 0x81, 0xC2,
    0x00, 0x00, 0x01, 0x00, 0x83, 0xC0, 0x08, 0x48, 0x89, 0x15, 0x5C, 0x00,
    0x00, 0x00, 0x89, 0x05, 0x4E, 0x00, 0x00, 0x00, 0xE9, 0x49, 0xFF, 0xFF,
    0xFF, 0x48, 0x63, 0xC2, 0x5B, 0x48, 0xC1, 0xE0, 0x0A, 0x48, 0x03, 0x05,
    0x4A, 0x00, 0x00, 0x00, 0xC3, 0x48, 0x2B, 0x3D, 0x42, 0x00, 0x00, 0x00,
    0xB9, 0x00, 0x00, 0x01, 0x00, 0x6A, 0x01, 0x48, 0x89, 0xF8, 0x48, 0x8B,
    0x35, 0x29, 0x00, 0x00, 0x00, 0x48, 0x99, 0x48, 0xF7, 0xF9, 0xB9, 0x00,
    0x04, 0x00, 0x00, 0x49, 0x90, 0x48, 0x97, 0x48, 0x99, 0x48, 0xF7, 0xF9,
    0x48, 0x97, 0x58, 0x89, 0xF9, 0xD3, 0xE0, 0x48, 0x98, 0x4A, 0x31, 0x04,
    0xC6, 0xC3, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    // 0x31, 0xC0, 0x31, 0xD2, 0x48, 0xC7, 0xC0, 0x0C, 0x00, 0x00, 0x00, 0x48,
    // 0x89, 0xD7, 0x0F, 0x05, 0x48, 0x89, 0xC0, 0x48, 0x89, 0x05, 0x00, 0x00,
    // 0x00, 0x00, 0x48, 0x89, 0x05, 0x00, 0x00, 0x00, 0x00, 0xC3, 0x31, 0xC0,
    // 0x39, 0xC2, 0x7E, 0x0B, 0x8A, 0x0C, 0x06, 0x88, 0x0C, 0x07, 0x48, 0xFF,
    // 0xC0, 0xEB, 0xF1, 0xC3, 0x8D, 0x47, 0xFF, 0xB9, 0x00, 0x04, 0x00, 0x00,
    // 0x41, 0x54, 0x99, 0x55, 0xF7, 0xF9, 0x53, 0x41, 0x90, 0x45, 0x89, 0xC3,
    // 0x44, 0x8B, 0x15, 0x00, 0x00, 0x00, 0x00, 0x6A, 0xFF, 0x31, 0xFF, 0x48,
    // 0x8B, 0x35, 0x00, 0x00, 0x00, 0x00, 0x41, 0xF7, 0xDB, 0x5A, 0x31, 0xC0,
    // 0x41, 0x39, 0xFA, 0x7E, 0x38, 0x48, 0x8B, 0x2C, 0x3E, 0x89, 0xC3, 0x31,
    // 0xC9, 0x45, 0x8D, 0x63, 0xFF, 0x48, 0x0F, 0xA3, 0xCD, 0x72, 0x10, 0xFF,
    // 0xC0, 0x41, 0x39, 0xD8, 0x75, 0x0B, 0x41, 0x8D, 0x14, 0x0C, 0x48, 0x63,
    // 0xD2, 0xEB, 0x02, 0x31, 0xC0, 0xFF, 0xC1, 0x83, 0xF9, 0x40, 0x74, 0x04,
    // 0x89, 0xC3, 0xEB, 0xDD, 0x48, 0xFF, 0xC7, 0x41, 0x83, 0xC3, 0x40, 0xEB,
    // 0xC3, 0x48, 0x83, 0xFA, 0xFF, 0x75, 0x40, 0x49, 0x63, 0xC2, 0x48, 0x8D,
    // 0x84, 0x06, 0x08, 0x00, 0x01, 0x00, 0x48, 0xC7, 0xC0, 0x0C, 0x00, 0x00,
    // 0x00, 0x48, 0x89, 0xC7, 0x0F, 0x05, 0x49, 0x89, 0xC1, 0x48, 0x8D, 0xBE,
    // 0x00, 0x00, 0x01, 0x00, 0x44, 0x89, 0xD2, 0xE8, 0x56, 0xFF, 0xFF, 0xFF,
    // 0x83, 0x05, 0x00, 0x00, 0x00, 0x00, 0x08, 0x48, 0x81, 0x05, 0x00, 0x00,
    // 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0xE9, 0x62, 0xFF, 0xFF, 0xFF, 0x48,
    // 0x92, 0x5B, 0x5D, 0x48, 0xC1, 0xE0, 0x0A, 0x41, 0x5C, 0x48, 0x03, 0x05,
    // 0x00, 0x00, 0x00, 0x00, 0xC3, 0x48, 0x2B, 0x3D, 0x00, 0x00, 0x00, 0x00,
    // 0xB9, 0x00, 0x00, 0x01, 0x00, 0x6A, 0x01, 0x48, 0x89, 0xF8, 0x48, 0x8B,
    // 0x35, 0x00, 0x00, 0x00, 0x00, 0x48, 0x99, 0x48, 0xF7, 0xF9, 0xB9, 0x00,
    // 0x04, 0x00, 0x00, 0x49, 0x90, 0x48, 0x97, 0x48, 0x99, 0x48, 0xF7, 0xF9,
    // 0x48, 0x97, 0x58, 0x89, 0xF9, 0xD3, 0xE0, 0x48, 0x98, 0x4A, 0x31, 0x04,
    // 0xC6, 0xC3
};

std::vector<uint8_t> IS_TRUE_IMPL = {
    0x48, 0x83, 0xF8, 0x10, 0x74, 0x02, 0xEB, 0x08, 0x48, 0xC7, 0xC0,
    0x00, 0x00, 0x00, 0x00, 0xC3, 0x48, 0x83, 0xF8, 0x04, 0x74, 0x07,
    0x48, 0x83, 0xF8, 0x08, 0x74, 0x01, 0xC3, 0x48, 0x8B, 0x03, 0xC3};

size_t STATIC_KEYS = 0;
size_t WORK_KEYS = std::numeric_limits<size_t>::max();

std::vector<int> STACK_INDICES = {0};

CodeTriple gen_code_internal(Node *ast, std::vector<SymbolTable> *tables,
                             int current_table_index) {
  CodeTriple out;
  switch (ast->construct) {
  case ROOT:
    out.append(CodeTriple(EXE_PROLOGUE));
    // no break is intentional
  case FIL:
#ifdef DEBUG
    std::print("ROOT or FIL\n");
#endif
    for (auto a : ast->children)
      out.append(gen_code_internal(&a, tables, current_table_index));
    break;
  case IDENT: {
#ifdef DEBUG
    std::print("IDENT\n");
#endif
    uint32_t so = (*tables)[current_table_index]
                      .get(ast->value, tables)
                      .value()
                      .stack_offset;
    std::vector<uint8_t> rax = {0x48, 0x8b, 0x85};
    for (size_t i = 0; i < 4; i++)
      rax.push_back(*(((uint8_t *)&so) + i));
    std::vector<uint8_t> rbx = {0x48, 0x8b, 0x9d};
    so += 8;
    for (size_t i = 0; i < 4; i++)
      rbx.push_back(*(((uint8_t *)&so) + i));
    out.append(CodeTriple(rax)); // mov rax, QWORD PTR [rbp+so]
    out.append(CodeTriple(rbx)); // mov rbx, QWORD PTR [rbp+so+8]
    break;
  }

  case RETURN:
#ifdef DEBUG
    std::print("RETURN\n");
#endif
    out.append(
        gen_code_internal(&ast->children[0], tables, current_table_index));
    out.append(CodeTriple(RETURN_LAST_VAR));
    out.append(CodeTriple(FUNCTION_EPILOGUE));
    break;
  case FUNBLOCK: {
#ifdef DEBUG
    std::print("FUNBLOCK\n");
#endif

    CodeTriple out2(JUMP_STARTER);
    auto current_work_key = WORK_KEYS--;
    out2.replacement_keys.emplace(out2.code.size(), current_work_key);
    out2.append(CodeTriple(EMPTY_ADDRESS));

    std::string name = ast->children[0].value;

    out2.replacement_indices.emplace(
        (*tables)[current_table_index].symbols[name].replacement_index,
        out2.code.size());

    auto child_index =
        get_table_index_from_parent_and_name(tables, current_table_index, name);

    for (size_t i = 1; i < ast->children.size() - 1; i++) {
      int j = ast->children.size() - i;
      (*tables)[child_index].symbols[ast->children[i].value].set_stack_offset(
          j * 16);
    }

    STACK_INDICES.push_back(16);
    out2.append(CodeTriple(FUNCTION_PROLOGUE));
    out2.append(gen_code_internal(&ast->children[ast->children.size() - 1],
                                  tables, child_index));
    out2.append(CodeTriple(FUNCTION_EPILOGUE));
    STACK_INDICES.pop_back();
    out2.replacement_indices.emplace(current_work_key, out2.code.size());
    out.append(out2);
    std::println("{:x}", ENTRY);
    break;
  }

  case FUNCALL: {
#ifdef DEBUG
    std::print("FUNCALL\n");
#endif
    int i = (*tables)[current_table_index]
                .get(ast->children[0].value, tables)
                .value()
                .replacement_index;
    for (auto nya = ast->children.begin() + 1; nya != ast->children.end();
         nya++) {
      out.append(gen_code_internal(&*nya, tables, current_table_index));
      out.append(CodeTriple(PUSH_RAX));
      out.append(CodeTriple(PUSH_RBX));
    }

    out.append(CodeTriple(PUSH_RAX));
    out.append(CodeTriple(PUSH_RAX));

    out.append(CodeTriple(CALL_STARTER));
    out.replacement_keys.emplace(out.code.size(), i);
    out.append(CodeTriple(EMPTY_ADDRESS));

    for (Node _ : ast->children) {
      out.append(CodeTriple(POP_RAX));
      out.append(CodeTriple(POP_RBX));
    }
    break;
  }
  case IFBLOCK: {
    out.append(
        gen_code_internal(&ast->children[0], tables, current_table_index));
    uint64_t a = 0x80000258;
    out.append(CodeTriple(CALL_ADDRESS(a)));
    auto ifcode =
        gen_code_internal(&ast->children[1], tables, current_table_index);

    auto elsecode = CodeTriple();
    if (ast->children.size() >= 3)
      elsecode =
          gen_code_internal(&ast->children[2], tables, current_table_index);

    if (elsecode.code.size() != 0) {
      int l = elsecode.code.size();
      ifcode.append(CodeTriple({0xe9, (uint8_t)l, (uint8_t)(l >> 8),
                                (uint8_t)(l >> 16), (uint8_t)(l >> 24)}));
    }
    int l = ifcode.code.size();
    out.append(CodeTriple({0x48, 0x83, 0xF8, 0x00, 0x0F, 0x85, (uint8_t)l,
                           (uint8_t)(l >> 8), (uint8_t)(l >> 16),
                           (uint8_t)(l >> 24)}));
    out.append(ifcode);
    out.append(elsecode);
    break;
  }
  case ASSIGN: {
    out.append(
        gen_code_internal(&ast->children[1], tables, current_table_index));
    out.append(CodeTriple(PUSH_RAX));
    out.append(CodeTriple(PUSH_RBX));

    auto so = STACK_INDICES.back();
    if (current_table_index != 0)
      so += 16 * (*tables)[current_table_index]
                          [(*tables)[current_table_index].function]
                              .subtypes.size();

    STACK_INDICES.back() += 16;

    (*tables)[current_table_index]
        .symbols[ast->children[0].value]
        .set_stack_offset(so);

    break;
  }
  case INT: {
#ifdef DEBUG
    std::print("INT\n");
#endif
    uint64_t i = std::atoi(ast->value.c_str());
    uint8_t *i_point = (uint8_t *)&i;
    std::vector<uint8_t> i_vec = std::vector<uint8_t>(i_point, i_point + 8);
    out.append(CodeTriple(MOV_RBX_RIP));
    out.append(CodeTriple(i_vec));
    out.append(CodeTriple(MOV_RAX_TYPE(TYPE_INT)));
    break;
  }

  case TRUE: {
#ifdef DEBUG
    std::print("TRUE\n");
#endif
    std::vector<uint8_t> i_vec = std::vector<uint8_t>(0x01);
    out.append(CodeTriple(MOV_RBX_RIP));
    out.append(CodeTriple(i_vec));
    out.append(CodeTriple(MOV_RAX_TYPE(TYPE_BOOL)));
    break;
  }

  case FALSE: {
#ifdef DEBUG
    std::print("FALSE\n");
#endif
    std::vector<uint8_t> i_vec = std::vector<uint8_t>(0x00);
    out.append(CodeTriple(MOV_RBX_RIP));
    out.append(CodeTriple(i_vec));
    out.append(CodeTriple(MOV_RAX_TYPE(TYPE_BOOL)));
    break;
  }

  case NONE: {
#ifdef DEBUG
    std::print("NONE\n");
#endif
    std::vector<uint8_t> i_vec = std::vector<uint8_t>(0x00);
    out.append(CodeTriple(MOV_RBX_RIP));
    out.append(CodeTriple(i_vec));
    out.append(CodeTriple(MOV_RAX_TYPE(TYPE_NONE)));
    break;
  }

  case STR: {
#ifdef DEBUG
    std::print("STR\n");
#endif
    const char *str = ast->value.c_str();
    int64_t size = ast->value.size();

    out.append(CodeTriple(MOV_RDI_VAL(size + 8)));
    out.append(CodeTriple(CALL_ADDRESS((uint64_t)0x800000ac)));
    out.append(CodeTriple({0x48, 0x89, 0xC1})); // mov rcx,rax
    out.append(CodeTriple(MOV_RCX_PTR_VAL(size)));
    out.append(CodeTriple({0x48, 0x83, 0xC1, 0x08})); // add rcx,0x08
    for (int i = 0; i < size; i++) {
      out.append(CodeTriple(MOV_RCX_PTR_BYTE((unsigned char)str[i])));
      out.append(CodeTriple({0x48, 0x83, 0xC1, 0x01})); // add rcx,0x01
    }
    out.append(CodeTriple({0x48, 0x89, 0xC3})); // mov rbx,rax
    out.append(CodeTriple(MOV_RAX_TYPE(TYPE_STRING)));
    break;
  }

  case LIST: {
    int64_t size = ast->children.size();
    out.append(CodeTriple(MOV_RDI_VAL(16 * size + 8)));
    out.append(CodeTriple(CALL_ADDRESS((uint64_t)0x800000ac)));
    out.append(CodeTriple({0x48, 0x89, 0xC1})); // mov rcx,rax
    out.append(CodeTriple(MOV_RCX_PTR_VAL(size)));
    out.append(CodeTriple(PUSH_RAX));
    out.append(CodeTriple(PUSH_RAX));

    auto so = STACK_INDICES.back();
    if (current_table_index != 0)
      so += 16 * (*tables)[current_table_index]
                          [(*tables)[current_table_index].function]
                              .subtypes.size();

    STACK_INDICES.back() += 16;

    for (auto i : ast->children) {
      out.append(gen_code_internal(&i, tables, current_table_index));
      out.append(CodeTriple(MOV_RCX_RBP_DEC(so)));
      out.append(CodeTriple({
          0x48, 0x89, 0x01,       /*mov [rcx],rax*/
          0x48, 0x83, 0xC1, 0x08, /*add rcx,8*/
          0x48, 0x89, 0x19,       /*mov [rcx],rbx*/
          0x48, 0x83, 0xC1, 0x08  /*add rcx,8*/
      }));
    }

    out.append(CodeTriple(MOV_RCX_RBP_DEC(so - 8)));
    out.append(CodeTriple(MOV_RAX_TYPE(TYPE_ARRAY)));
    out.append(CodeTriple({0x48, 0x89, 0xCB})); // mov rcx
    break;
  }

  case AND: {
    ;
    break;
  }

  default:
    std::print("!!!!!!!!!!!!!!!!!!!!!!!!!!!{}\n",
               object_to_string(ast->construct));
    // exit(-1);
  }
  return out;
}

CodeTriple gen_code(Node *ast, std::vector<SymbolTable> *tables) {
  // base = 0x40 + 0x38 * 1 + 0x80000000 = 0x80000078
  auto out = CodeTriple(MALLOC_IMPL);
  std::println("{:x}", ENTRY);
  ENTRY += MALLOC_IMPL.size();
  std::println("{:x}", ENTRY);
  // is_true = base + sizeof(MALLOC_IMPL) + 0 = 0x80000258
  out.append(CodeTriple(IS_TRUE_IMPL));
  ENTRY += IS_TRUE_IMPL.size();
  std::println("{:x}", ENTRY);
  auto a = gen_code_internal(ast, tables, 0);
  std::println("{}:{}", out.code.size(), a.code.size());
  out.append(a);
  out.append(CodeTriple(EXIT_0));
  std::println("{}", out.code.size());
  return out;
}
