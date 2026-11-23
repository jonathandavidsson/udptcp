#define _DEFAULT_SOURCE 1
#include <stdlib.h>
#include <stdio.h>

#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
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







    return EXIT_SUCCESS;
}
