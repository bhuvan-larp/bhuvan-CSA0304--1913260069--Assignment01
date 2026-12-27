#include "arrays.h"

static void show(const char *what, const int *a, int n)
{
    printf("%-30s:", what);
    for (int i = 0; i < n; i++) printf(" %d", a[i]);
    printf("\n");
}

int main(void)
{
    int a[32], n = 0, x;
    FILE *f = fopen("inputs/waiting.txt", "r");
    if (!f) { perror("inputs/waiting.txt"); return 1; }
    while (n < 31 && fscanf(f, "%d", &x) == 1) a[n++] = x;
    fclose(f);
    show("Waiting list", a, n);
    printf("insert 99 at 2 -> %ld shifts\n", ins_at(a, &n, 32, 2, 99));
    show("after insert", a, n);
    printf("delete at 0    -> %ld shifts\n", del_at(a, &n, 0));
    show("after delete", a, n);
    printf("search 5       -> index %d (0 shifts)\n", lin_search(a, n, 5));
    printf("search 100     -> index %d\n", lin_search(a, n, 100));
    printf("reverse        -> %ld swaps\n", reverse(a, n));
    show("after reverse", a, n);
    return 0;
}
