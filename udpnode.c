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


    struct sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    
    int listen_port;

    if(argc!=4) {
        fprintf(stderr,"Usage: %s <local_port> <next_host> <next_port>\n",argv[0]);
        exit(EXIT_FAILURE);
    }

    int server_socket = socekt(AF_INET,SOCK_DGRAM,0);

    struct sockaddr_in server_addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(listen_port);

    if(bind(server_socket, (struct sockaddr*) &addr, sizeof(addr)) < 0){
		perror_exit("bind()");
	}


    const char *local_port = argv[1];
    const char *next_host = argv[2];
    const char *next_port = argv[3];





    return EXIT_SUCCESS;
}