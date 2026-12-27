/* Checks four Queue axioms against whichever implementation is linked. */
#include <stdio.h>
#include "queue.h"

static void check(const char *axiom, int ok)
{
    printf("%-52s %s\n", axiom, ok ? "PASS" : "FAIL");
}

int main(void)
{
    Queue q;
    int a, b;
    printf("Implementation: %s\n", QUEUE_KIND);

    q_create(&q);
    check("A1 IsEmpty(Create()) = true", q_is_empty(&q));

    q_enqueue(&q, 7);
    check("A2 IsEmpty(Enqueue(q, x)) = false", !q_is_empty(&q));

    q_front(&q, &a);
    check("A3 Front(Enqueue(Create(), x)) = x", a == 7);

    q_enqueue(&q, 8);
    q_front(&q, &b);
    check("A4 Front(Enqueue(q, y)) = Front(q) if q not empty", b == a);

    q_destroy(&q);
    return 0;
}
