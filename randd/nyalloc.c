#include <stdint.h>
#include <stdio.h>

#define SUBLOCK_SIZE 1024
#define CORE_WIDTH 8

void *heap_base;
void *heap_end;

int table_size = 0;

inline void *sys_brk(intptr_t inc) __attribute__((always_inline));
inline void *sys_brk(intptr_t inc) {
  void *out;
  asm volatile("mov $12, %%rax\n"
               "mov %1, %%rdi\n"
               "syscall\n"
               "mov %%rax, %0"
               : "+g"(out)
               : "g"(inc)
               : "rax", "rdi");
  return out;
}

void *_nyalloc(int l) {
  void *out = sys_brk(0);
  sys_brk((uintptr_t)out + l + 8 /*just to be sure*/);
  return out;
}
