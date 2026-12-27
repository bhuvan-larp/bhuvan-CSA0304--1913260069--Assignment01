#include "arrays.h"

int main(void)
{
    static int A[6][8];                    /* lower bounds 1: A[1..6][1..8] */
    uintptr_t base = (uintptr_t)&A[0][0];
    int ok = 0;
    srand(3);
    printf("%-8s %16s %16s %6s\n", "Cell", "Computed offset", "Pointer offset", "Match");
    for (int k = 0; k < 10; k++) {
        int i = 1 + rand() % 6, j = 1 + rand() % 8;
        uintptr_t c = loc_row(base, i, j, 1, 6, 1, 8, sizeof(int)) - base;
        uintptr_t p = (uintptr_t)&A[i - 1][j - 1] - base;
        ok += c == p;
        printf("[%d][%d]   %16lu %16lu %6s\n", i, j, (unsigned long)c,
               (unsigned long)p, c == p ? "yes" : "NO");
    }
    printf("%d of 10 match\n", ok);
    return 0;
}
