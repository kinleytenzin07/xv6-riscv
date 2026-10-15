#include "kernel/types.h"
#include "user/user.h"

int
main(void)
{
  printf("Initial priority: %d\n", getpriority());

  if(setpriority(20) < 0 || getpriority() != 20){
    printf("FAIL: set/get priority\n");
    exit(1);
  }
  printf("Updated priority: %d\n", getpriority());

  if(setpriority(-1) != -1 || setpriority(50) != -1
     || getpriority() != 20){
    printf("FAIL: invalid priority handling\n");
    exit(1);
  }
  printf("Invalid priorities rejected; priority remains 20\n");
  printf("PASS\n");
  exit(0);
}
