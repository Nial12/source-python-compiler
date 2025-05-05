#include "malloc.c"
#include <stdint.h>

void strgen(char *str) {
  int size = 0;
  for (; str[size] != 0; size++)
    ;
  char *p = _malloc(size + 8);
  *((int64_t *)p) = size;
  char *sp = p + 8;
  for (; *str; str++)
    *(sp++) = *str;

  /* asm volatile("mov %%rbx, [%%rip+2]\n" // syscall print */
  /*              "jmp short 0x8\n"        // choose stdout */
  /*              "mov \n"                 // choose stdout */
  /*              : */
  /*              : "g"(p), "g"(char_number)); */
}

int main() { return 0; }
