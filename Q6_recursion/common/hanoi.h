#ifndef HANOI_H
#define HANOI_H
#include <stdio.h>
static unsigned long long moves;

static inline void hanoi(int n, char from, char via, char to, int print)
{
    if (n <= 0) return;
    hanoi(n - 1, from, to, via, print);
    moves++;
    if (print) printf("  move disk %d: %c -> %c\n", n, from, to);
    hanoi(n - 1, via, from, to, print);
}
#endif
