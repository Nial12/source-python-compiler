#include <stdint.h>
#include <stdio.h>

#define TYPE_INT (0x01)
#define TYPE_BOOL (0x02)
#define TYPE_STRING (0x04)
#define TYPE_ARRAY (0x08)
#define TYPE_NONE (0x10)

void __attribute__((optimize(0))) __attribute__((noinline)) PRINT(char c) {
  volatile char *d = &c;
  asm volatile("mov %0, %%rsi     \n"
               "mov $1, %%rax     \n"
               "mov $1, %%rdi     \n"
               "mov $1, %%rdx     \n"
               "syscall           \n"
               :
               : "g"(d)
               : "rax", "rdi", "rdx", "rsi");
}

void __attribute__((optimize(0))) __attribute__((noinline))
sys_print_aux(volatile int64_t x[2]);

void __attribute__((optimize(0))) __attribute__((noinline))
sys_print_int(volatile int64_t inc) {
  /* asm volatile("mov    %0,%%rax                                  \n" */
  /*              "movabs $0x8000000000000000,%%r13                 \n" */
  /*              "and    %%rax,%%r13                               \n" */
  /*              "test   %%r13,%%r13                               \n" */
  /*              "je     FIRST_DIGIT                               \n" */
  /*              "mov    %%rax,%%r12                               \n" */
  /*              "mov    $0x1,%%rax                                \n" */
  /*              "mov    $0x1,%%rdi                                \n" */
  /*              "mov    $0x1,%%rdx                                \n" */
  /*              "push   $0x2d                                     \n" */
  /*              "mov    %%rsp,%%rsi                               \n" */
  /*              "syscall                                          \n" */
  /*              "sub    $0x1,%%rsp                                \n" */
  /*              "mov    %%r12,%%rax                               \n" */
  /*              "imul   $0xffffffffffffffff,%%rax,%%rax           \n" */
  /*              "FIRST_DIGIT:                                     \n" */
  /*              "mov    $0xa,%%r13d                               \n" */
  /*              "mov    $0x0,%%r8d                                \n" */
  /*              "mov    $0x0,%%edx                                \n" */
  /*              "movabs $0x8ac7230489e80000,%%r10                 \n" */
  /*              "\n" */
  /*              "div    %%r10                                     \n" */
  /*              "mov    %%rdx,%%r12                               \n" */
  /*              "test   %%rax,%%rax                               \n" */
  /*              "jne    PRINT                                     \n" */
  /*              "\n" */
  /*              "LOOP:                                            \n" */
  /*              "mov    $0x0,%%edx                                \n" */
  /*              "mov    %%r10,%%rax                               \n" */
  /*              "div    %%r13                                     \n" */
  /*              "mov    %%rax,%%r10                               \n" */
  /*              "test   %%r10,%%r10                               \n" */
  /*              "je     ZERO_CHECK                                \n" */
  /*              "mov    %%r12,%%rax                               \n" */
  /*              "div    %%r10                                     \n" */
  /*              "mov    %%rdx,%%r12                               \n" */
  /*              "mov    $0x0,%%r9d                                \n" */
  /*              "test   %%r8,%%r8                                 \n" */
  /*              "jne    PRINT                                     \n" */
  /*              "test   %%rax,%%rax                               \n" */
  /*              "jne    PRINT                                     \n" */
  /*              "jmp    LOOP                                      \n" */
  /*              "\n" */
  /*              "PRINT:                                           \n" */
  /*              "mov    $0x1,%%r8d                                \n" */
  /*              "add    $0x30,%%rax                               \n" */
  /*              "push   %%rax                                     \n" */
  /*              "mov    $0x1,%%eax                                \n" */
  /*              "mov    $0x1,%%edi                                \n" */
  /*              "mov    $0x1,%%edx                                \n" */
  /*              "mov    %%rsp,%%rsi                               \n" */
  /*              "syscall                                          \n" */
  /*              "sub    $0x8,%%rsp                                \n" */
  /*              "jmp    LOOP                                      \n" */
  /*              "\n" */
  /*              "PRINT_END:                                       \n" */
  /*              "mov    $0x1,%%r8d                                \n" */
  /*              "add    $0x30,%%rax                               \n" */
  /*              "push   %%rax                                     \n" */
  /*              "mov    $0x1,%%rax                                \n" */
  /*              "mov    $0x1,%%rdi                                \n" */
  /*              "mov    $0x1,%%rdx                                \n" */
  /*              "mov    %%rsp,%%rsi                               \n" */
  /*              "syscall                                          \n" */
  /*              "sub    $0x8,%%rsp                                \n" */
  /*              "jmp    END                                       \n" */
  /*              "\n" */
  /*              "ZERO_CHECK:                                      \n" */
  /*              "test   %%r8,%%r8                                 \n" */
  /*              "mov    $0x0,%%rax                                \n" */
  /*              "je     PRINT_END                                 \n" */
  /*              "\n" */
  /*              "END:" ::"g"(inc)); */

  /* printf("step 3\n"); */
  volatile int64_t digit;
  volatile int64_t mod = inc;
  if (inc < 0) {
    PRINT('-');
    mod = mod * -1;
  } else if (inc == 0) {
    PRINT('0');
    return;
  }
  /* printf("mod = %ld\n", mod); */
  volatile int64_t b = 0;
  for (volatile int64_t tens = 1e18; tens != 0; tens /= 10) {
    digit = mod / tens;
    mod %= tens;
    /* printf("digit = %ld, mod = %ld, tens = %ld\n", digit, mod, tens); */
    if (digit != 0 || b) {
      PRINT(digit + '0');
      b = 1;
    }
  }

  return;
}

void __attribute__((optimize(0))) __attribute__((noinline))
sys_print_bool(volatile int64_t inc) {
  if (inc == 0) {
    PRINT('F');
    PRINT('a');
    PRINT('l');
    PRINT('s');
    PRINT('e');
  } else {
    PRINT('T');
    PRINT('r');
    PRINT('u');
    PRINT('e');
  }
  return;
}

void __attribute__((optimize(0))) __attribute__((noinline))
sys_print_string(volatile int64_t inc) {
  volatile char *str = (char *)((int64_t *)inc + 1);
  volatile int64_t char_number = ((int64_t *)inc)[0];

  asm volatile(
      "mov $1, %%rax\n" // syscall print
      "mov $1, %%rdi\n" // choose stdout
      "mov %1, %%rdx\n" // print char_number chars
      "mov %0, %%rsi\n" // mettre le string dans les parametre du syscall
      "syscall\n"
      :
      : "g"(str), "g"(char_number)
      : "rax", "rdi", "rdx", "rsi");
}

void __attribute__((optimize(0))) __attribute__((noinline))
sys_print_array(volatile int64_t inc) {
  volatile int64_t *arr = (void *)inc;
  volatile int64_t size = arr[0];

  PRINT('[');

  for (volatile int64_t k = 0; k < size; k++) {
    if (arr[2 * k + 1] == TYPE_STRING)
      PRINT('"');
    sys_print_aux(&(arr[2 * k + 1]));
    if (arr[2 * k + 1] == TYPE_STRING)
      PRINT('"');
    if (k + 1 != size) {
      PRINT(',');
      PRINT(' ');
    }
  }

  PRINT(']');
  return;
}

void __attribute__((optimize(0))) __attribute__((noinline))
sys_print_none(volatile int64_t inc) {
  PRINT('N');
  PRINT('o');
  PRINT('n');
  PRINT('e');
  return;
}

void __attribute__((optimize(0))) __attribute__((noinline))
sys_print_aux(volatile int64_t x[2]) {
  volatile int64_t type = x[0];
  volatile int64_t val = x[1];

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
  } else {
    PRINT('E');
    PRINT('R');
    PRINT('R');
    PRINT('O');
    PRINT('R');
    PRINT(' ');
    PRINT('U');
    PRINT('N');
    PRINT('K');
    PRINT('N');
    PRINT('O');
    PRINT('W');
    PRINT('N');
    PRINT(' ');
    PRINT('T');
    PRINT('Y');
    PRINT('P');
    PRINT('E');
    PRINT(':');
    PRINT(' ');
    sys_print_int(type);
  }
  return;
}

void __attribute__((optimize(0))) __attribute__((noinline))
sys_println(volatile int64_t type, volatile int64_t value) {
  volatile int64_t x[2] = {type, value};
  sys_print_aux(x);
  /* printf("step 1\n"); */
  /* int64_t x[2] = {TYPE_NONE, 0}; */
  /* sys_print_aux(x); */
  /* printf("step 2\n"); */
  PRINT('\n');
  return;
}

void __attribute__((optimize(0))) __attribute__((noinline))
sys_print(volatile int64_t type, volatile int64_t value) {
  volatile int64_t x[2] = {type, value};
  sys_print_aux(x);
  /* printf("step 1\n"); */
  /* int64_t x[2] = {TYPE_NONE, 0}; */
  /* sys_print_aux(x); */
  /* printf("step 2\n"); */
  return;
}

int main() {
  sys_println(TYPE_NONE, 0);
  sys_println(TYPE_BOOL, 0);
  /* sys_print(TYPE_ARRAY, 1); */
  sys_println(TYPE_INT, 1002003004005006007);
  sys_print(TYPE_ARRAY, 1002003004005006007);
  return 0;
}
