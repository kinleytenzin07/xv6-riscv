#include "kernel/types.h"
#include "user/user.h"

int
main(void)
{
  int gate[2];
  int priorities[] = {10, 30, 20};

  if(pipe(gate) < 0 || setpriority(49) < 0)
    exit(1);

  for(int i = 0; i < 3; i++){
    int pid = fork();
    if(pid < 0)
      exit(1);

    if(pid == 0){
      char token;
      close(gate[1]);
      setpriority(priorities[i]);
      if(read(gate[0], &token, 1) != 1)
        exit(1);
      close(gate[0]);

      volatile uint work = 0;
      for(uint j = 0; j < 20000000; j++)
        work++;

      printf("Finished priority %d\n", getpriority());
      exit(0);
    }
  }

  close(gate[0]);
  write(gate[1], "xxx", 3);
  close(gate[1]);

  for(int i = 0; i < 3; i++)
    wait(0);

  exit(0);
}
