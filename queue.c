#include "queue.h"

void initialize_queue(Queue *q) {
    q->count = 0;

    pthread_mutex_init(&q->mutex, NULL);
    pthread_cond_init(&q->not_empty, NULL);
    pthread_cond_init(&q->not_full, NULL);
}

msg_data dequeue(Queue *q) {
    pthread_mutex_lock(&q->mutex);

    while (q->count == 0) {
        pthread_cond_wait(&q->not_empty, &q->mutex);
    }

    msg_data message = q->items[0];

    for (int i = 0; i < q->count - 1; i++) {
        q->items[i] = q->items[i + 1];
    }

    q->count--;

    pthread_cond_signal(&q->not_full);

    pthread_mutex_unlock(&q->mutex);

    return message;
}

void enqueue(Queue *q, msg_data message) {
    pthread_mutex_lock(&q->mutex);

    while (q->count == QUEUE_SIZE) {
        pthread_cond_wait(&q->not_full, &q->mutex);
    }

    q->items[q->count] = message;
    q->count++;

    pthread_cond_signal(&q->not_empty);

    pthread_mutex_unlock(&q->mutex);
}

void destroy_queue(Queue *q) {
    pthread_mutex_destroy(&q->mutex);
    pthread_cond_destroy(&q->not_empty);
    pthread_cond_destroy(&q->not_full);
}

bool isEmpty(Queue *q) {
    pthread_mutex_lock(&q->mutex);

    bool empty = (q->count == 0);

    pthread_mutex_unlock(&q->mutex);

    return empty;
}



