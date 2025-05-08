#include <stdint.h>

#define TYPE_INT (0x01)
#define TYPE_BOOL (0x02)
#define TYPE_STRING (0x04)
#define TYPE_ARRAY (0x08)
#define TYPE_NONE (0x10)

#define PRINT(c)                                                               \
  asm volatile("mov $0x01, %%r8   \n"                                          \
               "add $32, %%rax    \n"                                          \
               "push %%rax        \n"                                          \
               "mov $1, %%rax     \n"                                          \
               "mov $1, %%rax     \n"                                          \
               "mov $1, %%rax     \n"                                          \
               "mov %%rsp, %%rsi  \n"                                          \
               "syscall           \n"                                          \
               "sub $8, %%rsp     \n"                                          \
               :                                                               \
               : "g"(c))

void sys_print_aux(int64_t x[2]);

void sys_print_int(int64_t inc) {
  asm volatile("mov    %0,%%rax                                  \n"
               "movabs $0x8000000000000000,%%r13                 \n"
               "and    %%rax,%%r13                               \n"
               "test   %%r13,%%r13                               \n"
               "je     FIRST_DIGIT                               \n"
               "mov    %%rax,%%r12                               \n"
               "mov    $0x1,%%eax                                \n"
               "mov    $0x1,%%edi                                \n"
               "mov    $0x1,%%edx                                \n"
               "push   $0x2d                                     \n"
               "mov    %%rsp,%%rsi                               \n"
               "syscall                                          \n"
               "sub    $0x1,%%rsp                                \n"
               "mov    %%r12,%%rax                               \n"
               "imul   $0xffffffffffffffff,%%rax,%%rax           \n"
               "FIRST_DIGIT:                                     \n"
               "mov    $0xa,%%r13d                               \n"
               "mov    $0x0,%%r8d                                \n"
               "mov    $0x0,%%edx                                \n"
               "movabs $0x8ac7230489e80000,%%r10                 \n"
               "\n"
               "div    %%r10                                     \n"
               "mov    %%rdx,%%r12                               \n"
               "test   %%rax,%%rax                               \n"
               "jne    PRINT                                     \n"
               "\n"
               "LOOP:                                            \n"
               "mov    $0x0,%%edx                                \n"
               "mov    %%r10,%%rax                               \n"
               "div    %%r13                                     \n"
               "mov    %%rax,%%r10                               \n"
               "test   %%r10,%%r10                               \n"
               "je     ZERO_CHECK                                \n"
               "mov    %%r12,%%rax                               \n"
               "div    %%r10                                     \n"
               "mov    %%rdx,%%r12                               \n"
               "mov    $0x0,%%r9d                                \n"
               "test   %%r8,%%r8                                 \n"
               "jne    PRINT                                     \n"
               "test   %%rax,%%rax                               \n"
               "jne    PRINT                                     \n"
               "jmp    LOOP                                      \n"
               "\n"
               "PRINT:                                           \n"
               "mov    $0x1,%%r8d                                \n"
               "add    $0x30,%%rax                               \n"
               "push   %%rax                                     \n"
               "mov    $0x1,%%eax                                \n"
               "mov    $0x1,%%edi                                \n"
               "mov    $0x1,%%edx                                \n"
               "mov    %%rsp,%%rsi                               \n"
               "syscall                                          \n"
               "sub    $0x8,%%rsp                                \n"
               "jmp    LOOP                                      \n"
               "\n"
               "PRINT_END:                                       \n"
               "mov    $0x1,%%r8d                                \n"
               "add    $0x30,%%rax                               \n"
               "push   %%rax                                     \n"
               "mov    $0x1,%%eax                                \n"
               "mov    $0x1,%%edi                                \n"
               "mov    $0x1,%%edx                                \n"
               "mov    %%rsp,%%rsi                               \n"
               "syscall                                          \n"
               "sub    $0x8,%%rsp                                \n"
               "jmp    END                                       \n"
               "\n"
               "ZERO_CHECK:                                      \n"
               "test   %%r8,%%r8                                 \n"
               "mov    $0x0,%%eax                                \n"
               "je     PRINT_END                                 \n"
               "\n"
               "END:" ::"g"(inc));
}

void sys_print_bool(int64_t inc) {
  if (inc == 0) {
    PRINT('f');
    PRINT('a');
    PRINT('l');
    PRINT('s');
    PRINT('e');
  } else {
    PRINT('t');
    PRINT('r');
    PRINT('u');
    PRINT('e');
  }
}

void sys_print_string(int64_t inc) {
  char *str = (char *)((int64_t *)inc + 1);
  int64_t char_number = ((int64_t *)inc)[0];
  char_number = 4;

  asm volatile(
      "mov $1, %%rax\n" // syscall print
      "mov $1, %%rdi\n" // choose stdout
      "mov %1, %%rdx\n" // print char_number chars
      "mov %0, %%rsi\n" // mettre le string dans les parametre du syscall
      "syscall\n"
      :
      : "g"(str + 1), "g"(char_number));
}

void sys_print_array(int64_t inc) {
  int64_t *arr = (void *)inc;
  int64_t size = arr[0];

  PRINT('[');

  for (int64_t k = 0; k < size; k++) {
    sys_print_aux(&(arr[2 * k + 1]));
    if (k + 1 != size) {
      PRINT(',');
      PRINT(' ');
    }
  }

  PRINT(']');
}

void sys_print_none(__attribute__((unused)) int64_t inc) {
  PRINT('n');
  PRINT('o');
  PRINT('n');
  PRINT('e');
}

void sys_print_aux(int64_t x[2]) {
  int64_t type = x[0];
  int64_t val = x[1];

  if (type == TYPE_INT) {
    sys_print_int(val);
  } else if (type == TYPE_BOOL) {
    sys_print_bool(val);
  } else if (type == TYPE_STRING) {
    sys_print_string(val);
  } else if (type == TYPE_ARRAY) {
    sys_print_array(val);
  } else if (type == TYPE_NONE) {
    sys_print_none(val);
  }
}

void sys_print(void) {
  int64_t *x;
  asm volatile("mov %0, %%rbp" : "+r"(x) :);
  sys_print_aux(x + 1);
  PRINT('\n');
}

int main() {
  sys_print();
  return 0;
}
