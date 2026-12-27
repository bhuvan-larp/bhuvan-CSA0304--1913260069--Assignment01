#include <stdio.h>
#include "rec.h"

static void show_fact(int n)
{
    if (fact(n)) printf("fact(%d)%*s= %llu\n", n, n < 10 ? 7 : 6, "", fact(n));
    else printf("fact(%d)      -> rejected (overflows 64 bits)\n", n);
}

int main(void)
{
    int a[] = {2, 4, 6, 8};
    double p;
    show_fact(0); show_fact(1); show_fact(20); show_fact(21);
    printf("gcd(0, 0)     = %ld\n", gcd(0, 0));
    printf("gcd(0, 5)     = %ld\n", gcd(0, 5));
    power(2, 0, &p);
    printf("power(2, 0)   = %g\n", p);
    power(2, -3, &p);
    printf("power(2, -3)  = %g\n", p);
    printf("power(0, -1)  -> %s\n", power(0, -1, &p) ? "value" : "rejected (undefined)");
    printf("absent key 5  -> %d\n", bsearch_rec(a, 0, 3, 5));
    printf("empty array   -> %d\n", bsearch_rec(a, 0, -1, 5));
    return 0;
}
