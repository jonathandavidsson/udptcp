#define _DEFAULT_SOURCE 1
#include "protocol.h"
#include "udpnode.h"
#include "election.h"

void perror_exit(char msg[]){
	perror(msg);
	exit(EXIT_FAILURE);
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

void send_message(int udp_socket, msg_data message_data, char *next_host, const char *next_port) {
    char buffer[MAX_MSG_SIZE];

    if(pack_message(buffer, &message_data) < 0) {
        fprintf(stderr, "Error packing message\n");
        exit(EXIT_FAILURE);
    }

    struct addrinfo *next_info = get_next_node_info(next_host, next_port);

    ssize_t bytes_sent = sendto(udp_socket, buffer, sizeof(buffer), 0,
                                next_info->ai_addr, next_info->ai_addrlen);

    freeaddrinfo(next_info);

    if (bytes_sent < 0) {
        perror_exit("sendto()");
    }

    if(bytes_sent != MAX_MSG_SIZE) {
        fprintf(stderr, "Wrong size on message\n");
        exit(EXIT_FAILURE);
    }
}

int receive_message(int udp_socket, msg_data *message){
    char buffer[MAX_MSG_SIZE];
    struct sockaddr_in sender_addr;
    socklen_t sender_addr_len = sizeof(sender_addr);

    ssize_t bytes_received = recvfrom(udp_socket, buffer, sizeof(buffer), MSG_TRUNC,
                                      (struct sockaddr*)&sender_addr, &sender_addr_len);

    if (bytes_received < 0) {
        perror_exit("recvfrom()");
    }

    if (bytes_received != MAX_MSG_SIZE) {
        return -1;
    }

    return parse_message(buffer, message);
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

    participant_info node_info;
    msg_data in_msg;
    msg_data out_msg;

    if(initiate_election(&node_info, listen_port, &out_msg) != 0){
        fprintf(stderr, "Error initiating election\n");
        exit(EXIT_FAILURE);
    }

    send_message(udp_socket, out_msg, argv[2], argv[3]);


    char fdqn[256];
    if(getFQDN(fdqn, sizeof(fdqn)) != 0){

    char node_id[256];
    snprintf(node_id, sizeof(node_id), "%s,%d", fdqn, listen_port);

    struct timespec start_time;
    struct timespec end_time;

    long lap_count = 0;
    double total_time = 0.0;

    while (1) {
        msg_data message_data;

        if (receive_message(udp_socket, &message_data) != 0) {
            continue;
        }

        if(election(&node_info, &in_msg, &out_msg) == 1){
            if(node_info.is_leader == 1){
                if(in_msg.type == ELECTION_OVER){
                    clock_gettime(CLOCK_MONOTONIC, &start_time);
                }else if( in_msg.type == MESSAGE){
                    clock_gettime(CLOCK_MONOTONIC, &end_time);
                    double elapsed_time = (double)(end_time.tv_sec - start_time.tv_sec) +
                                          (double)(end_time.tv_nsec - start_time.tv_nsec) / 1e9;
                    lap_count++;
                    total_time += elapsed_time;
                    printf("Time taken for message to circulate: %.6f seconds\n", elapsed_time);
                    clock_gettime(CLOCK_MONOTONIC, &start_time);
                }
            }
            send_message(udp_socket, message_data, argv[2], argv[3]);
        }
    }
    return EXIT_SUCCESS;
}
