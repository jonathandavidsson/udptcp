#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include "protocol.h"

void perror_exit(char msg[]){
	perror(msg);
	exit(EXIT_FAILURE);
}

int main(int argc,char *argv[]){

    int listen_port;

    if(argc!=4) {
        fprintf(stderr,"Usage: %s <local_port> <next_host> <next_port>\n",argv[0]);
        exit(EXIT_FAILURE);
    }






}