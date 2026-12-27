/* Measures the distance between locals in successive frames (build with -O0). */
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

static void probe(int depth, uintptr_t prev)
{
    volatile char local = 0;
    uintptr_t here = (uintptr_t)&local;
    if (depth == 2) {
        printf("measured bytes per frame of a small recursive function: %lu\n",
               (unsigned long)(prev > here ? prev - here : here - prev));
        return;
    }
    probe(depth + 1, here);
}

int main(void)
{
    probe(0, 0);
    return 0;
}
