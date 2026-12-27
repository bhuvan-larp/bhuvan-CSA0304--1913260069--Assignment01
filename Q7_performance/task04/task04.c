#include "perf.h"

static int depth_max;
static int bs_rec(const int *a, int lo, int hi, int key, int depth)
{
    if (depth > depth_max) depth_max = depth;
    if (lo > hi) return -1;
    int mid = lo + (hi - lo) / 2;
    if (a[mid] == key) return mid;
    return a[mid] < key ? bs_rec(a, mid + 1, hi, key, depth + 1)
                        : bs_rec(a, lo, mid - 1, key, depth + 1);
}

int main(void)
{
    printf("Auxiliary bytes (local variables, independent of n):\n");
    printf("  linear search    : %zu (i)\n", sizeof(int));
    printf("  binary (loop)    : %zu (lo, hi, mid)\n", 3 * sizeof(int));
    printf("  insertion sort   : %zu (i, j, key)\n", 3 * sizeof(int));
    printf("  selection sort   : %zu (i, j, min, temp)\n", 4 * sizeof(int));
    printf("\nRecursive binary search, maximum depth (searching an absent key)\n");
    printf("%9s %10s %22s\n", "n", "max depth", "floor(log2 n)+2");
    for (int n = 10; n <= 1000000; n *= 10) {
        int *a = make_input(n, SORTED), lg = 0;
        for (int m = n; m > 1; m /= 2) lg++;
        depth_max = 0;
        bs_rec(a, 0, n - 1, a[n - 1] + 1, 1);
        printf("%9d %10d %22d\n", n, depth_max, lg + 2);
        free(a);
    }
    return 0;
}
