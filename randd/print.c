#include <stdint.h>

#define TYPE_INT (0x01)
#define TYPE_BOOL (0x02)
#define TYPE_STRING (0x04)
#define TYPE_ARRAY (0x08)
#define TYPE_NONE (0x10)

#define PRINT(c)                                                               \
  (asm volatile("mov r8, 0x01\n"                                               \
                "add rax, '0'\n"                                               \
                "push rax    \n"                                               \
                "mov rax, 1  \n"                                               \
                "mov rdi, 1  \n"                                               \
                "mov rdx, 1  \n"                                               \
                "mov rsi, rsp\n"                                               \
                "syscall     \n"                                               \
                "sub rsp, 8  \n" : : "g"(c);))

void sys_print_int(int64_t inc) {
  asm volatile("mov rax, %0                  \n"
               "mov r13, 0x8000000000000000  \n"
               "and r13, rax                 \n"
               "test r13,r13                 \n"
               "jz FIRST_DIGIT               \n"
               "mov r12, rax                 \n"
               "mov rax, 1                   \n"
               "mov rdi, 1                   \n"
               "mov rdx, 1                   \n"
               "push '-'                     \n"
               "mov rsi, rsp                 \n"
               "syscall                      \n"
               "sub rsp, 1                   \n"
               "mov rax, r12                 \n"
               "IMUL rax, -1                 \n"
               "FIRST_DIGIT:                 \n"
               "mov r13, 10                  \n"
               "mov r8, 0                    \n"
               "mov rdx, 0                   \n"
               "mov r10, 10000000000000000000\n"
               "div r10                      \n"
               "mov r12, rdx                 \n"
               "test rax, rax                \n"
               "jnz PRINT                    \n"
               "LOOP:                        \n"
               "mov rdx, 0                   \n"
               "mov rax, r10                 \n"
               "div r13                      \n"
               "mov r10, rax                 \n"
               "test r10,r10                 \n"
               "jz ZERO_CHECK                \n"
               "mov rax, r12                 \n"
               "div r10                      \n"
               "mov r12, rdx                 \n"
               "mov r9,0                     \n"
               "test r8, r8                  \n"
               "jnz PRINT                    \n"
               "test rax, rax                \n"
               "jnz PRINT                    \n"
               ";cette adresse               \n"
               "jmp LOOP                     \n"
               "PRINT:                       \n"
               "mov r8, 0x01                 \n"
               "add rax, '0'                 \n"
               "push rax                     \n"
               "mov rax, 1                   \n"
               "mov rdi, 1                   \n"
               "mov rdx, 1                   \n"
               "mov rsi, rsp                 \n"
               "syscall                      \n"
               "sub rsp, 8                   \n"
               "jmp LOOP                     \n"
               "PRINT_END:                   \n"
               "mov r8, 0x01                 \n"
               "add rax, 32                  \n"
               "push rax                     \n"
               "mov rax, 1                   \n"
               "mov rdi, 1                   \n"
               "mov rdx, 1                   \n"
               "mov rsi, rsp                 \n"
               "syscall                      \n"
               "sub rsp, 8                   \n"
               "jmp END                      \n"
               "ZERO_CHECK:                  \n"
               "test r8,r8                   \n"
               "mov rax, 0                   \n"
               "jz PRINT_END                 \n"

               "END:" ::"g"(inc));
}

void sys_print_bool(int64_t inc) {
  void *in;
  int64_t char_number;
  char tru[] = {'t', 'r', 'u', 'e'};
  char fal[] = {'f', 'a', 'l', 's', 'e'};

  if (inc == 0) {
    char_number = 5;
    in = fal;
  } else {
    char_number = 4;
    in = tru;
  }

  asm volatile(
      "mov $1, %%rax\n" // syscall print
      "mov $1, %%rdi\n" // choose stdout
      "mov %1, %%rdx\n" // print char_number chars
      "mov %0, %%rsi\n" // mettre le string dans les parametre du syscall
      "syscall\n"
      :
      : "g"(in), "g"(char_number));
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

void sys_print_none(__attribute__((unused)) int64_t inc) {
  int64_t char_number;
  char none[] = {'n', 'o', 'n', 'e'};
  char_number = 4;

  asm volatile(
      "mov $1, %%rax\n" // syscall print
      "mov $1, %%rdi\n" // choose stdout
      "mov %1, %%rdx\n" // print char_number chars
      "mov %0, %%rsi\n" // mettre le string dans les parametre du syscall
      "syscall\n"
      :
      : "g"(none), "g"(char_number));
}

void sys_print(int64_t x[2]) {
  int64_t type = x[0];
  int64_t val = x[1];

  if (type == TYPE_INT) {

  } else if (type == TYPE_BOOL) {
    sys_print_bool(val);
  } else if (type == TYPE_STRING) {
    sys_print_string(val);
  } else if (type == TYPE_ARRAY) {
    /* sys_print_array(val); */
  } else if (type == TYPE_NONE) {
    sys_print_none(val);
  }
}

int main() {
  sys_print_int(1);
  sys_print_int(0);
  return 0;
}
