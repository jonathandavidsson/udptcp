#define _DEFAULT_SOURCE 1
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#include "protocol.h"

void perror_exit(char msg[]){
	perror(msg);
	exit(EXIT_FAILURE);
}
int getFQDN(char *fqdn, size_t n)
    {
    char hostname[256];
    int r = gethostname(hostname, 256);
    if (r != 0) {
    return 1;
    }
    struct addrinfo h = {0};
    h.ai_family = AF_INET;
    h.ai_socktype = SOCK_STREAM;
    h.ai_flags = AI_CANONNAME;
    struct addrinfo *info;
    if (getaddrinfo(hostname, NULL, &h, &info) != 0) {
    return 2;
    }
    strncpy(fqdn, info->ai_canonname, n);
    freeaddrinfo(info);return 0;
}

struct addrinfo* get_next_node_info(char *next_host, const char *next_port) {
    struct addrinfo hints = {0};
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_DGRAM;

    struct addrinfo *next_info;

    int error = getaddrinfo(next_host, next_port, &hints, &next_info);

    if (error != 0) {
        fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(error));
        exit(EXIT_FAILURE);
    }
    return next_info;
}

void send_election_message(int udp_socket, struct addrinfo *next_info, const char *node_id) {
    char election_message[100];
    int length = snprintf(election_message, sizeof(election_message), "ELECTION\n%s\n", node_id);
    sendto(udp_socket, election_message, length, 0, next_info->ai_addr, next_info->ai_addrlen);
}

void recieve_election_message(int udp_socket, char *buffer, size_t buffer_size, struct sockaddr_in *sender_addr) {
    
   
}


int main(int argc,char *argv[]){
    if(argc!=4) {
        fprintf(stderr,"Usage: %s <local_port> <next_host> <next_port>\n",argv[0]);
        exit(EXIT_FAILURE);
    }
    int listen_port = strtol(argv[1],NULL,10);

    struct sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(listen_port);

    int udp_socket = socket(AF_INET,SOCK_DGRAM,0);

    if(udp_socket < 0){
        perror_exit("socket()");
    }

    /* server_fd är fildeskriptorn som returnerades från anropet till funktionen socket */
    int reuseaddr=1;
    if (setsockopt(udp_socket, SOL_SOCKET, SO_REUSEADDR, &reuseaddr,
    sizeof(reuseaddr))==-1) {
    perror("Server Socket: ");
    }

    if(bind(udp_socket, (struct sockaddr*) &addr, sizeof(addr)) < 0){
		perror_exit("bind()");
	}

    char fdqn[256];
    int result = getFQDN(fdqn, sizeof(fdqn));

    if(result != 0) {
        fprintf(stderr, "Error getting FQDN: %d\n", result);
        exit(EXIT_FAILURE);
    }

    char node_id[256];
    snprintf(node_id, sizeof(node_id), "%s,%d", fdqn, listen_port);

    char buffer[100];
   
    while(1){
        ssize_t n = recvfrom(udp_socket, buffer, sizeof(buffer), 0, (struct sockaddr*)NULL, NULL);

        if (n < 0) {
            perror_exit("recvfrom()");
        }

        struct addrinfo *next_info = get_next_node_info(argv[2], argv[3]);
    }

    return EXIT_SUCCESS;
}
