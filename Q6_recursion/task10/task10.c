#include <time.h>
#include "hanoi.h"

int main(void)
{
    printf("Moves for n <= 4:\n");
    for (int n = 1; n <= 4; n++) {
        printf("n = %d\n", n);
        moves = 0;
        hanoi(n, 'A', 'B', 'C', 1);
    }
    printf("\n%3s %10s %10s %6s\n", "n", "moves", "2^n - 1", "Match");
    for (int n = 1; n <= 20; n++) {
        moves = 0;
        hanoi(n, 'A', 'B', 'C', 0);
        unsigned long long e = (1ULL << n) - 1;
        printf("%3d %10llu %10llu %6s\n", n, moves, e, moves == e ? "yes" : "NO");
    }
    moves = 0;
    clock_t t0 = clock();
    hanoi(25, 'A', 'B', 'C', 0);
    double ms = 1000.0 * (double)(clock() - t0) / CLOCKS_PER_SEC;
    printf("\nn = 25 without printing: %llu moves in %.1f ms\n", moves, ms);
    return 0;
}
