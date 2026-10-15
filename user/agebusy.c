#include "kernel/types.h"
#include "user/user.h"

int
main(void)
{
  int start = uptime();
  while (uptime() - start < 3000) {
  }
  exit(0);
}
