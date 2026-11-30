#ifndef UDPNODE_H
#define UDPNODE_H
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <time.h>
#include "election.h"

void perror_exit(char msg[]);
    
int getFQDN(char *fqdn, size_t n);

struct addrinfo* get_next_node_info(char *next_host, const char *next_port);

void send_message(int udp_socket, msg_data message_data, struct addrinfo *next_node);

int receive_message(int udp_socket, msg_data *message);
#endif