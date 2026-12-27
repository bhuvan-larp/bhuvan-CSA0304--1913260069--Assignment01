#include <stdio.h>
#include "queue.h"

static const char *name(QStatus s)
{
    return s == Q_OK ? "Q_OK" : s == Q_EMPTY ? "Q_EMPTY" : s == Q_FULL ? "Q_FULL" : "Q_NOMEM";
}

int main(void)
{
    Queue q;
    int x = 0;
    q_create(&q);
    printf("== %s, capacity %d ==\n", QUEUE_KIND, CAPACITY);
    printf("Dequeue on empty : %s\n", name(q_dequeue(&q, &x)));
    for (int t = 1; t <= CAPACITY; t++) q_enqueue(&q, t);
    printf("Enqueue on full  : %s\n", name(q_enqueue(&q, 99)));

    for (int i = 0; i < CAPACITY; i++) q_dequeue(&q, &x);
    printf("After %d dequeues : size=%d\n", CAPACITY, q_size(&q));
    for (int t = 0; t < CAPACITY; t++) q_enqueue(&q, 100 + t);
    printf("Wrap-around refill, order:");
    while (q_dequeue(&q, &x) == Q_OK) printf(" %d", x);
    printf("\n");

    /* wrap while partly full (needs a free slot besides the held token) */
    if (CAPACITY > 1) {
        q_enqueue(&q, 1);
        for (int t = 2; t < 2 + 3 * CAPACITY; t++) {
            q_enqueue(&q, t);
            q_dequeue(&q, &x);
        }
        printf("After %d rotations: size=%d, last dequeued=%d\n",
               3 * CAPACITY, q_size(&q), x);
    } else {
        printf("Capacity 1: queue alternates between empty and full.\n");
    }
    printf("\n");
    q_destroy(&q);
    return 0;
}
