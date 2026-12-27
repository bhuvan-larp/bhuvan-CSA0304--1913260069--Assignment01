#include <stdio.h>
#include <time.h>
#include "queue.h"

#define RUNS 5
static volatile long sink;

int main(void)
{
    const long sizes[] = {100000L, 1000000L};
    printf("Implementation: %s, mean of %d runs\n", QUEUE_KIND, RUNS);
    printf("%10s %12s %14s\n", "Pairs", "Mean (ms)", "ns per pair");
    for (int s = 0; s < 2; s++) {
        double total = 0;
        for (int r = 0; r < RUNS; r++) {
            Queue q;
            int x = 0;
            long sum = 0;
            q_create(&q);
            clock_t t0 = clock();
            for (long i = 0; i < sizes[s]; i++) {
                q_enqueue(&q, (int)i);
                q_dequeue(&q, &x);
                sum += x;
            }
            total += (double)(clock() - t0);
            sink = sum;
            q_destroy(&q);
        }
        double ms = 1000.0 * total / CLOCKS_PER_SEC / RUNS;
        printf("%10ld %12.3f %14.2f\n", sizes[s], ms, ms * 1e6 / (double)sizes[s]);
    }
    return 0;
}
