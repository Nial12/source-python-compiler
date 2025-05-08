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
               : "g"(inc));
  return out;
}

void init() {
  heap_base = sys_brk(0);
  heap_end = heap_base;
};

void _memcpy(void *to, void *from, int size) {
  for (int i = 0; i < size; i++)
    ((int8_t *)to)[i] = ((int8_t *)from)[i];
}

void *_malloc(int l) {
  int required;
  int found;
  int64_t place;
start:
  required = ((l - 1) / SUBLOCK_SIZE) + 1;
  found = 0;
  place = -1;
  for (int j = 0; j < table_size; j++) {
    /* printf("%i:%i\n", j, table_size); */
    for (int i = 0; i < CORE_WIDTH * 8; i++) {
      if ((*(uint64_t *)(heap_end + j) >> i) & 1) {
        found = 0;
      } else {
        found++;
        if (found == required) {
          place = j * CORE_WIDTH * 8 + i - required + 1;
          goto afterloop;
        }
      }
    }
  }
afterloop:
  if (place == -1) {
    sys_brk((uintptr_t)heap_end + table_size + SUBLOCK_SIZE * CORE_WIDTH * 8 +
            CORE_WIDTH * 8);
    _memcpy(heap_end + SUBLOCK_SIZE * CORE_WIDTH * 8, heap_end, table_size);
    for (int i = 0; i < 8; i++)
      *(uint64_t *)(heap_end + table_size + i) = 0;
    heap_end += SUBLOCK_SIZE * CORE_WIDTH * 8;
    table_size += CORE_WIDTH;
    goto start;
  }
  return heap_base + place * SUBLOCK_SIZE;
}

void _free(void *a) {
  int64_t place = (a - heap_base) / SUBLOCK_SIZE;
  *((uint64_t *)heap_end + place / (CORE_WIDTH * 8)) ^=
      1 << place % (CORE_WIDTH * 8);
}

int main() {
  init();
  _malloc(1);
}
