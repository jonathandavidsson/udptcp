#include <stdlib.h>
#include <stdio.h>

#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#include "protocol.h"

void perror_exit(char msg[]){
	perror(msg);
	exit(EXIT_FAILURE);
}

int main(int argc,char *argv[]){
    if(argc!=4) {
        fprintf(stderr,"Usage: %s <local_port> <next_host> <next_port>\n",argv[0]);
        exit(EXIT_FAILURE);
    }
    int listen_port = atoi(argv[1]);

    struct sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(listen_port);

    int udp_socket = socket(AF_INET,SOCK_DGRAM,0);

    if(udp_socket < 0){
        perror_exit("socket()");
    }

    if(bind(udp_socket, (struct sockaddr*) &addr, sizeof(addr)) < 0){
		perror_exit("bind()");
	}

    




    return EXIT_SUCCESS;
}