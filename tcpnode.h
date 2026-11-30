#ifndef TCPNODE_H
#define TCPNODE_H

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <time.h>
#include <pthread.h>
#include "queue.h"

typedef struct {
    int socket;
    Queue *q;
    participant_info *node_info;
} thread_args;

void perror_exit(char msg[]);

struct addrinfo* get_next_node_info(char *next_host, const char *next_port);

int connect_to_next_node(char *next_host, const char *next_port);

void send_message(int send_socket, msg_data message_data);

int receive_message(int recieve_socket, msg_data *message);

void *send_message_thread_func(void *arg);

void *recieve_message_thread_func(void *arg);


#endif