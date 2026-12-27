/* Demonstrates the circular array queue (build without -DUSE_LIST). */
#include <stdio.h>
#include "queue.h"

int main(void)
{
    Queue q;
    int x;
    q_create(&q);
    printf("Implementation: %s, capacity %d\n", QUEUE_KIND, CAPACITY);
    for (int t = 1; t <= CAPACITY + 1; t++)
        printf("enqueue %d -> %s\n", t, q_enqueue(&q, t) == Q_OK ? "ok" : "FULL");
    while (q_dequeue(&q, &x) == Q_OK) printf("dequeue -> %d\n", x);
    printf("empty: %d\n", q_is_empty(&q));
    q_destroy(&q);
    return 0;
}
