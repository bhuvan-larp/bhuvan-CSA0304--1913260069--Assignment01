#ifndef QUEUE_H
#define QUEUE_H
#include <stddef.h>

#ifndef CAPACITY
#define CAPACITY 5
#endif

typedef enum { Q_OK, Q_EMPTY, Q_FULL, Q_NOMEM } QStatus;

/* Compile with -DUSE_LIST to switch to the linked-list implementation. */
#ifdef USE_LIST
typedef struct Node { int token; struct Node *next; } Node;
typedef struct { Node *head, *tail; int size; } Queue;
#define QUEUE_KIND "linked list"
#else
typedef struct { int data[CAPACITY]; int front, rear, size; } Queue;
#define QUEUE_KIND "circular array"
#endif

void    q_create(Queue *q);
void    q_destroy(Queue *q);
QStatus q_enqueue(Queue *q, int token);
QStatus q_dequeue(Queue *q, int *token);
QStatus q_front(const Queue *q, int *token);
int     q_is_empty(const Queue *q);
int     q_is_full(const Queue *q);
int     q_size(const Queue *q);
/* For tracing only: array positions, or -1 where positions do not exist. */
int     q_front_index(const Queue *q);
int     q_rear_index(const Queue *q);
#endif
