#include <stdint.h>

#define TYPE_INT (0x01)
#define TYPE_BOOL (0x02)
#define TYPE_STRING (0x04)
#define TYPE_ARRAY (0x08)
#define TYPE_NONE (0x10)

void is_true() {
  asm("nop" :);
  uint64_t type;
  uint64_t value;
  asm("mov %%rax, %0" : "+g"(type));
  asm("mov %%rbx, %0" : "+g"(value));
  asm("nop" :);
  asm("nop" :);
  switch (type) {
  case TYPE_INT:
  case TYPE_BOOL:
    asm("mov %0, %%rax" ::"g"((uint64_t)(value != 0)));
    break;
  case TYPE_STRING:
  case TYPE_ARRAY:
    asm("mov %0, %%rax" ::"g"(*(uint64_t *)value));
    break;
  case TYPE_NONE:
    asm("mov $0, %%rax" :);
    break;
  }
  asm("nop" :);
}
