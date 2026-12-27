#include "arrays.h"

int main(void)
{
    static int A[16][18];                 /* A[-5..10][3..20] */
    uintptr_t base = (uintptr_t)&A[0][0];
    const long idx[][2] = {{-5, 3}, {2, 7}, {10, 20}};
    printf("%-9s %14s %14s %6s\n", "Element", "loc_row off", "pointer off", "Match");
    for (int k = 0; k < 3; k++) {
        long i = idx[k][0], j = idx[k][1];
        uintptr_t got = loc_row(base, i, j, -5, 10, 3, 20, sizeof(int));
        uintptr_t real = (uintptr_t)&A[i + 5][j - 3];
        printf("[%2ld][%2ld] %14lu %14lu %6s\n", i, j, (unsigned long)(got - base),
               (unsigned long)(real - base), got == real ? "yes" : "NO");
    }
    printf("\nHand-question check with base 1000, 4-byte elements, A[2][7]:\n");
    printf("row-major    = %lu\n", (unsigned long)loc_row(1000, 2, 7, -5, 10, 3, 20, 4));
    printf("column-major = %lu\n", (unsigned long)loc_col(1000, 2, 7, -5, 10, 3, 20, 4));
    return 0;
}
