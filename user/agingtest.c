#include "kernel/types.h"
#include "user/user.h"

int
main(void)
{
  int ready[2], gate[2];
  char ch;
  uint start;

  if(pipe(ready) < 0 || pipe(gate) < 0){
    printf("pipe failed\n");
    exit(1);
  }

  setpriority(49);
  start = uptime();

  int low = fork();
  if(low < 0){
    printf("fork failed\n");
    exit(1);
  }

  if(low == 0){
    close(ready[0]);
    close(gate[1]);
    setpriority(0);

    write(ready[1], "r", 1);
    close(ready[1]);

    read(gate[0], &ch, 1);
    close(gate[0]);

    printf("LOW priority 0 ran at %u ticks\n",
           uptime() - start);
    exit(0);
  }

  close(ready[1]);
  close(gate[0]);
  read(ready[0], &ch, 1);
  close(ready[0]);

  int high = fork();
  if(high < 0){
    printf("fork failed\n");
    exit(1);
  }

  if(high == 0){
    close(gate[1]);
    setpriority(49);

    while(uptime() - start < 800)
      ;

    printf("HIGH priority 49 finished at %u ticks\n",
           uptime() - start);
    exit(0);
  }

  write(gate[1], "g", 1);
  close(gate[1]);

  wait(0);
  wait(0);
  printf("Aging test complete\n");
  exit(0);
}
