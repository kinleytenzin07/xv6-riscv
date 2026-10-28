#include "kernel/types.h"
#include "user/user.h"

struct result {
  int priority;
  uint response;
  uint turnaround;
};

int
main(void)
{
  int gate[2], ready[2], results[2];
  int priorities[3] = {0, 20, 40};
  char ch;
  uint start;
  uint total_response = 0;
  uint total_turnaround = 0;
  struct result r;

  if(pipe(gate) < 0 || pipe(ready) < 0 ||
     pipe(results) < 0){
    printf("pipe failed\n");
    exit(1);
  }

  setpriority(49);

  for(int i = 0; i < 3; i++){
    int pid = fork();
    if(pid < 0){
      printf("fork failed\n");
      exit(1);
    }

    if(pid == 0){
      close(gate[1]);
      close(ready[0]);
      close(results[0]);

      setpriority(priorities[i]);
      write(ready[1], "r", 1);
      close(ready[1]);

      if(read(gate[0], &start, sizeof(start))
         != sizeof(start))
        exit(1);
      close(gate[0]);

      r.priority = priorities[i];
      r.response = uptime() - start;

      volatile uint work = 0;
      for(uint j = 0; j < 400000000; j++)
        work++;

      r.turnaround = uptime() - start;
      write(results[1], &r, sizeof(r));
      close(results[1]);
      exit(0);
    }
  }

  close(gate[0]);
  close(ready[1]);
  close(results[1]);

  for(int i = 0; i < 3; i++)
    read(ready[0], &ch, 1);
  close(ready[0]);

  start = uptime();
  for(int i = 0; i < 3; i++)
    write(gate[1], &start, sizeof(start));
  close(gate[1]);

  printf("Priority  Response  Turnaround (ticks)\n");

  for(int i = 0; i < 3; i++){
    if(read(results[0], &r, sizeof(r)) != sizeof(r)){
      printf("result read failed\n");
      exit(1);
    }

    printf("%d         %u         %u\n",
           r.priority, r.response, r.turnaround);
    total_response += r.response;
    total_turnaround += r.turnaround;
  }

  close(results[0]);
  for(int i = 0; i < 3; i++)
    wait(0);

  printf("Average response: %u.%u ticks\n",
         total_response / 3,
         (total_response % 3) * 10 / 3);
  printf("Average turnaround: %u.%u ticks\n",
         total_turnaround / 3,
         (total_turnaround % 3) * 10 / 3);
  exit(0);
}
