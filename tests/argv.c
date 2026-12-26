// See LICENSE for license details.
// riscv64-linux-gnu-gcc -static tests/argv.c -o argv && spike pk argv 345

#include <assert.h>
#include <stdint.h>
#include <string.h>
#include <sys/auxv.h>

int main(int argc, char** argv)
{
  uintptr_t random = getauxval(AT_RANDOM);
  assert(random != 0);
  assert(argc == 2);
  for (int i = 0; i < argc; i++) {
    uintptr_t arg = (uintptr_t)argv[i];
    assert(random + 16 <= arg || arg + strlen(argv[i]) < random);
  }
  assert(strcmp(argv[1], "345") == 0);
  return 0;
}
