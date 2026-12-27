#include <stdlib.h>
#include "hanoi.h"

int main(int argc, char **argv)
{
    int n = argc > 1 ? atoi(argv[1]) : 3;
    if (n < 1 || n > 20) { printf("use 1 <= n <= 20\n"); return 1; }
    moves = 0;
    hanoi(n, 'A', 'B', 'C', 1);
    printf("Total moves for %d disks: %llu\n", n, moves);
    return 0;
}
