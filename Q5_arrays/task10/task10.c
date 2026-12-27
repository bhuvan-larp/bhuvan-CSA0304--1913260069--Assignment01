#include "arrays.h"

int main(void)
{
    const int sizes[] = {1000, 10000};
    const char *where[] = {"index 0", "middle", "end"};
    printf("%6s %-8s %9s %10s\n", "n", "Position", "Measured", "n - pos");
    for (int s = 0; s < 2; s++)
        for (int k = 0; k < 3; k++) {
            int size = sizes[s], n = size;
            int *a = calloc((size_t)size + 1, sizeof *a);
            if (!a) return 1;
            int pos = k == 0 ? 0 : k == 1 ? size / 2 : size;
            long sh = ins_at(a, &n, size + 1, pos, 1);
            printf("%6d %-8s %9ld %10d\n", size, where[k], sh, size - pos);
            free(a);
        }
    return 0;
}
