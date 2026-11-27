#include "queue.h"

void initialize_queue(Queue *q){
    q->front = -1;
    q->rear = 0;

}

msg_data dequeue(Queue *q){
    if (isEmpty(q)){
        printf("ERROR, Queue is empty");
        return;
    }else{
        msg_data message = peek(q);
        q->front++;
        return message;
    }
}

void enqueue(Queue *q, msg_data message){
    q->items[q->rear] = message;
    q->rear++;

}

void destroy_queue(Queue *q);

bool isEmpty(Queue *q){
    return(q->front == q->rear - 1);
}

msg_data peek(Queue *q){
    if(isEmpty(q)){
        printf("queue is empty");
        return;
    }else{
        return q->items[q->front + 1];
    }
}


