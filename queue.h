#ifndef QUEUE_H
#define QUEUE_H

#include <pthread.h>
#include "protocol.h"
#include <stdbool.h>
#include "election.h"

#define QUEUE_SIZE 100

typedef struct {
    msg_data items[QUEUE_SIZE];
    int count;

    pthread_mutex_t mutex;
    pthread_cond_t not_empty;
    pthread_cond_t not_full;

} Queue;

void initialize_queue(Queue *q);
void enqueue(Queue *q, msg_data message);
msg_data dequeue(Queue *q);
void destroy_queue(Queue *q);

#endif
