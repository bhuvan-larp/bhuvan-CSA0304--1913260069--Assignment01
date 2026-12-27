#include <stdio.h>
#include "insert.h"

int main(void)
{
    int a[16], n = 0;
    Node *h = NULL;
    for (int i = 0; i < 8; i++) {
        arr_insert(a, &n, 16, i, i);
        list_insert(&h, i, i);
    }
    const char *where[] = {"front", "middle", "end"};
    printf("%-7s %4s %13s %11s\n", "Where", "pos", "Array shifts", "List hops");
    for (int k = 0; k < 3; k++) {
        int pos = k == 0 ? 0 : k == 1 ? n / 2 : n;
        long hops = list_insert(&h, pos, 100 + k);
        long shifts = arr_insert(a, &n, 16, pos, 100 + k);
        printf("%-7s %4d %13ld %11ld\n", where[k], pos, shifts, hops);
    }
    printf("Array:");
    for (int i = 0; i < n; i++) printf(" %d", a[i]);
    printf("\nList: ");
    for (Node *p = h; p; p = p->next) printf(" %d", p->v);
    printf("\n");
    list_free(h);
    return 0;
}
