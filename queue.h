#include <stdbool.h>
#include <stdio.h>
#include "protocol.h"
#define MAXSIZE 100
typedef struct{
    msg_data items[MAXSIZE];
    int front;
    int rear;
} Queue;

void initialize_queue(Queue *q);

msg_data dequeue(Queue *q);

void enqueue(Queue *q, msg_data *message);

void destroy_queue(Queue *q);

bool isEmpty(Queue *q);

msg_data peek(Queue *q);


