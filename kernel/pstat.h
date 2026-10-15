#ifndef XV6_PSTAT_H
#define XV6_PSTAT_H

enum procstate {
  UNUSED, USED, SLEEPING, RUNNABLE, RUNNING, ZOMBIE
};

struct rusage {
  uint cputime;
};

struct pstat {
  int pid;
  int priority;
  uint age;
  enum procstate state;
  uint64 size;
  int ppid;
  char name[16];
};

#endif

