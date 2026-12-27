#include <stdio.h>
#include "rec.h"

int main(void)
{
    int a[] = {3, 8, 15, 21, 34, 55, 89};
    double p;
    printf("fact(5)        = %llu\n", fact(5));
    printf("gcd(48, 18)    = %ld\n", gcd(48, 18));
    power(2, 10, &p);
    printf("power(2, 10)   = %g\n", p);
    printf("search 34      -> index %d\n", bsearch_rec(a, 0, 6, 34));
    printf("search 4       -> index %d\n", bsearch_rec(a, 0, 6, 4));
    return 0;
}
