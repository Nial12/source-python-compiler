#include "elf.hpp"

int ENTRY = 0x40 + 0x38 * 1;

std::vector<uint8_t> generate_file(CodeTriple triple) {
  Elf64_Ehdr h = {{0x7f, 'E', 'L', 'F', ELFCLASS64, ELFDATA2LSB, EV_CURRENT,
                   ELFOSABI_LINUX, 0, 0, 0, 0, 0, 0, 0, 0},
                  ET_EXEC,
                  EM_X86_64,
                  EV_CURRENT,
                  ENTRY + 0x80000000 /*entry*/,
                  0x40 /*phoff*/,
                  0 /*shoff*/,
                  0,
                  0x40,
                  0x38 /*phentsize*/,
                  1 /*phnum*/,
                  0 /*shentsize*/,
                  0 /*shnum*/,
                  0};
  Elf64_Phdr ph = {PT_LOAD,
                   PF_R | PF_W | PF_X,
                   0,
                   0x80000000,
                   0x80000000,
                   triple.code.size(),
                   triple.code.size(),
                   0};
  std::vector<uint8_t> out;

  uint8_t *p = (uint8_t *)&h;
  for (int i = 0; i < 0x40; i++)
    out.push_back(*(p + i));
  p = (uint8_t *)&ph;
  for (int i = 0; i < 0x38; i++)
    out.push_back(*(p + i));

  auto code = triple.get_final_code(0x40 + 0x38 * 1 + 0x80000000);
  for (uint8_t b : code)
    out.push_back(b);
  return out;
}
