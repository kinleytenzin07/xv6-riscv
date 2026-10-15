#include "kernel/types.h"
#include "user/user.h"

#define ROWS 1000
#define COLUMNS 1000

int
main(int argc, char **argv)
{
  static int a[ROWS][COLUMNS];
  static int b[ROWS][COLUMNS];
  static int c[ROWS][COLUMNS];
  int iterations = 1;
  int start = uptime();

  if (argc == 2)
    iterations = atoi(argv[1]);

  for (int n = 0; n < iterations; n++) {
    for (int i = 0; i < ROWS; i++) {
      for (int j = 0; j < COLUMNS; j++) {
        a[i][j] = 3;
        b[i][j] = 2;
        c[i][j] = 0;
      }
    }

    for (int i = 0; i < ROWS; i++) {
      for (int j = 0; j < COLUMNS; j++) {
        for (int k = 0; k < COLUMNS; k++)
          c[i][j] += a[i][k] * b[k][j];
      }
    }
  }

  printf("Time: %d ticks\n", uptime() - start);
  exit(0);
}
