/* Build with -DCAPACITY=1000, once without and once with -DUSE_LIST. */
#include <stdio.h>
#include "queue.h"

int main(void)
{
    Queue q;
    int count = 0;
    q_create(&q);
    for (int t = 0; t < 1000; t++)
        if (q_enqueue(&q, t) == Q_OK) count++;
#ifdef USE_LIST
    size_t nodes = 0;
    for (Node *n = q.head; n; n = n->next) nodes += sizeof *n;
    printf("Linked list, %d tokens\n", count);
    printf("  sizeof(Node)   = %zu\n", sizeof(Node));
    printf("  sizeof(Queue)  = %zu (header)\n", sizeof(Queue));
    printf("  node bytes     = %zu (counted by walking the list)\n", nodes);
    printf("  total          = %zu bytes (allocator bookkeeping not included)\n",
           nodes + sizeof(Queue));
#else
    printf("Circular array, %d tokens\n", count);
    printf("  data array     = %zu\n", sizeof q.data);
    printf("  indexes        = %zu\n", sizeof(Queue) - sizeof q.data);
    printf("  total          = %zu bytes (sizeof(Queue))\n", sizeof(Queue));
#endif
    q_destroy(&q);
    return 0;
}
