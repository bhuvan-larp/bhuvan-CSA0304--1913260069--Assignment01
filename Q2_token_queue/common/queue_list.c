#include <stdlib.h>
#include "queue.h"
#ifdef USE_LIST
void q_create(Queue *q) { q->head = q->tail = NULL; q->size = 0; }

void q_destroy(Queue *q)
{
    int x;
    while (q_dequeue(q, &x) == Q_OK) { }
}

int q_is_empty(const Queue *q) { return q->size == 0; }
int q_is_full(const Queue *q)  { return q->size == CAPACITY; }
int q_size(const Queue *q)     { return q->size; }

QStatus q_enqueue(Queue *q, int token)
{
    if (q_is_full(q)) return Q_FULL;
    Node *n = malloc(sizeof *n);
    if (!n) return Q_NOMEM;
    n->token = token;
    n->next = NULL;
    if (q->tail) q->tail->next = n; else q->head = n;
    q->tail = n;
    q->size++;
    return Q_OK;
}

QStatus q_dequeue(Queue *q, int *token)
{
    if (q_is_empty(q)) return Q_EMPTY;
    Node *n = q->head;
    *token = n->token;
    q->head = n->next;
    if (!q->head) q->tail = NULL;
    free(n);
    q->size--;
    return Q_OK;
}

QStatus q_front(const Queue *q, int *token)
{
    if (q_is_empty(q)) return Q_EMPTY;
    *token = q->head->token;
    return Q_OK;
}

int q_front_index(const Queue *q) { (void)q; return -1; }
int q_rear_index(const Queue *q)  { (void)q; return -1; }
#else
typedef int queue_list_unused;
#endif
