#include "queue.h"

void initialize_queue(Queue *q){
    q->front = -1;
    q->rear = 0;

}

msg_data dequeue(Queue *q){

}

void enqueue(Queue *q, msg_data *message);

void destroy_queue(Queue *q);

bool isEmpty(Queue *q);

msg_data peek(Queue *q);


