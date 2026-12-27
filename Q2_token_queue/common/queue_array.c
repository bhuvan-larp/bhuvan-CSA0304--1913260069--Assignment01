#include "queue.h"
#ifndef USE_LIST
void q_create(Queue *q)  { q->front = 0; q->rear = -1; q->size = 0; }
void q_destroy(Queue *q) { q_create(q); }
int q_is_empty(const Queue *q) { return q->size == 0; }
int q_is_full(const Queue *q)  { return q->size == CAPACITY; }
int q_size(const Queue *q)     { return q->size; }

QStatus q_enqueue(Queue *q, int token)
{
    if (q_is_full(q)) return Q_FULL;
    q->rear = (q->rear + 1) % CAPACITY;
    q->data[q->rear] = token;
    q->size++;
    return Q_OK;
}

QStatus q_dequeue(Queue *q, int *token)
{
    if (q_is_empty(q)) return Q_EMPTY;
    *token = q->data[q->front];
    q->front = (q->front + 1) % CAPACITY;
    q->size--;
    return Q_OK;
}

QStatus q_front(const Queue *q, int *token)
{
    if (q_is_empty(q)) return Q_EMPTY;
    *token = q->data[q->front];
    return Q_OK;
}

int q_front_index(const Queue *q) { return q->front; }
int q_rear_index(const Queue *q)  { return q->rear; }
#else
typedef int queue_array_unused;
#endif
