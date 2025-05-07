#include <stdint.h>

#define TYPE_INT (0x01)
#define TYPE_BOOL (0x02)
#define TYPE_STRING (0x04)
#define TYPE_ARRAY (0x08)
#define TYPE_NONE (0x10)

void sys_print_int(int64_t inc) {
  char c;
  char printed = 0;
  uint64_t dix = 1000000000000000000;
  for (int i = 19; i; i--) {
    c = inc / dix + '0';
    dix /= 10;
    if (!printed || c != '0') {

      asm volatile(
          "mov $1, %%rax\n" // syscall print
          "mov $1, %%rdi\n" // choose stdout
          "mov %1, %%rdx\n" // print char_number chars
          "mov %0, %%rsi\n" // mettre le string dans les parametre du syscall
          "syscall\n"
          :
          : "g"(&c), "g"(1));
      printed = 1;
    }
  }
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
