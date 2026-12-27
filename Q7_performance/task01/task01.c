#include "perf.h"

int main(void)
{
    int *a = make_input(10, RANDOM), *s = make_input(10, SORTED), b[10];
    printf("Input:");
    for (int i = 0; i < 10; i++) printf(" %d", a[i]);
    printf("\n");
    cmps = 0; int p = linear_search(a, 10, a[6]);
    printf("linear search : index %d, comparisons %llu\n", p, cmps);
    cmps = 0; p = binary_search(s, 10, s[6]);
    printf("binary search : index %d, comparisons %llu (sorted input)\n", p, cmps);
    memcpy(b, a, sizeof b);
    cmps = 0; insertion_sort(b, 10);
    printf("insertion sort: comparisons %llu\n", cmps);
    memcpy(b, a, sizeof b);
    cmps = 0; selection_sort(b, 10);
    printf("selection sort: comparisons %llu\nSorted:", cmps);
    for (int i = 0; i < 10; i++) printf(" %d", b[i]);
    printf("\n");
    free(a); free(s);
    return 0;
}
