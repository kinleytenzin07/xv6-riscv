#include "kernel/param.h"
#include "kernel/types.h"
#include "user/user.h"
#define MAXARGS 16

int 
main(int argc, char *argv[])
{
    int i, rc;
    char *newargv[MAXARGS];
    int priority;

    if(argc < 3){
        printf("Usage: pexec <priority> <command> [args...]\n");
        exit(-1);
    }

    if(argv[1][0] == '-')
      priority = -1;
    else
      priority = atoi(argv[1]);   
    if(setpriority(priority) < 0){
    fprintf(2, "pexec: priority must be 0-49\n");
    exit(1);
}
    for(i=2; i<argc; i++)
    newargv[i-2] = argv[i];
    newargv[argc-2] = 0;

    rc = fork();
    if (rc == 0)
        exec(newargv[0], newargv);
    wait(0);
    exit(0);
}
