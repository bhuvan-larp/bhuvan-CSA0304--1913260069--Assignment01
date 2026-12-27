#include <stdio.h>
#include <stdlib.h>
#include "insert.h"

int main(void)
{
    const int sizes[] = {1000, 10000};
    const char *where[] = {"front", "middle", "end"};
    printf("%6s %-7s %13s %11s\n", "n", "Where", "Array shifts", "List hops");
    for (int s = 0; s < 2; s++)
        for (int k = 0; k < 3; k++) {
            int size = sizes[s], n = size;
            int *a = malloc((size_t)(size + 1) * sizeof *a);
            Node *h = NULL;
            if (!a) return 1;
            for (int i = 0; i < size; i++) a[i] = i;
            for (int i = size - 1; i >= 0; i--) list_insert(&h, 0, i);
            int pos = k == 0 ? 0 : k == 1 ? size / 2 : size;
            long shifts = arr_insert(a, &n, size + 1, pos, -1);
            long hops = list_insert(&h, pos, -1);
            printf("%6d %-7s %13ld %11ld\n", size, where[k], shifts, hops);
            free(a);
            list_free(h);
        }
    return 0;
}
