#ifndef DRIVER_H
#define DRIVER_H
#include <stdio.h>
#include <string.h>
#include "queue.h"

static void show_state(const Queue *q)
{
    if (strcmp(QUEUE_KIND, "linked list") == 0)
        printf("front=-  rear=-  size=%d\n", q_size(q));
    else
        printf("front=%-2d rear=%-2d size=%d\n",
               q_front_index(q), q_rear_index(q), q_size(q));
}

/* Runs the command file through the Queue interface only. */
static int run_script(const char *path)
{
    FILE *f = fopen(path, "r");
    char line[64], result[40];
    Queue q;
    if (!f) { perror(path); return 1; }
    q_create(&q);
    printf("Implementation: %s, capacity %d\n", QUEUE_KIND, CAPACITY);
    while (fgets(line, sizeof line, f)) {
        int token, x;
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0') continue;
        if (sscanf(line, "ENQ %d", &token) == 1) {
            QStatus s = q_enqueue(&q, token);
            snprintf(result, sizeof result, "%s",
                     s == Q_OK ? "ok" : s == Q_FULL ? "FULL" : "NO MEMORY");
        } else if (strcmp(line, "DEQ") == 0) {
            if (q_dequeue(&q, &x) == Q_OK) snprintf(result, sizeof result, "got %d", x);
            else snprintf(result, sizeof result, "EMPTY");
        } else if (strcmp(line, "FRONT") == 0) {
            if (q_front(&q, &x) == Q_OK) snprintf(result, sizeof result, "front %d", x);
            else snprintf(result, sizeof result, "EMPTY");
        } else if (strcmp(line, "SIZE") == 0) {
            snprintf(result, sizeof result, "size %d", q_size(&q));
        } else {
            snprintf(result, sizeof result, "bad command");
        }
        printf("%-8s -> %-9s | ", line, result);
        show_state(&q);
    }
    fclose(f);
    q_destroy(&q);
    return 0;
}
#endif
