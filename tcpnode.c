
#define _DEFAULT_SOURCE 1
#include "protocol.h"
#include "tcpnode.h"
#include "election.h"
#include "queue.h"


void perror_exit(char msg[]){
	perror(msg);
	exit(EXIT_FAILURE);
}

struct addrinfo* get_next_node_info(char *next_host, const char *next_port) {
    struct addrinfo hints = {0};
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;

    struct addrinfo *next_info;

    int error = getaddrinfo(next_host, next_port, &hints, &next_info);

    if (error != 0) {
        fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(error));
        exit(EXIT_FAILURE);
    }
    return next_info;
}


int connect_to_next_node(char *next_host, const char *next_port){
    struct addrinfo *next_info = get_next_node_info(next_host, next_port);

    int send_socket;

    while (1){
        send_socket = socket(AF_INET, SOCK_STREAM, 0);

        if(send_socket < 0){
            perror_exit("socket()");
        }
        if(connect(send_socket, next_info->ai_addr, next_info->ai_addrlen) ==0){
            break;
        }
        close(send_socket);
        usleep(200000);
    }
    freeaddrinfo(next_info);

    return send_socket;
}

void send_message(int send_socket, msg_data message_data){
    char buffer[MAX_MSG_SIZE];

    if(pack_message(buffer, &message_data) < 0){
        fprintf(stderr, "Error packing message\n");
        exit(EXIT_FAILURE);
    }

   size_t total_sent = 0;

   while(total_sent < MAX_MSG_SIZE){
        ssize_t bytes_sent = send(send_socket, buffer + total_sent, MAX_MSG_SIZE - total_sent, 0);
        if(bytes_sent < 0){
            perror_exit("send()");
        }
        if(bytes_sent == 0){
            fprintf(stderr, "no_bytes_sent");
            exit(EXIT_FAILURE);
        }

        total_sent +=bytes_sent;

   }

}

int receive_message(int recieve_socket, msg_data *message){
    char buffer[MAX_MSG_SIZE];

    size_t total_recieved = 0;

    while(total_recieved < MAX_MSG_SIZE){
        ssize_t bytes_recieved = recv(recieve_socket, buffer + total_recieved, MAX_MSG_SIZE - total_recieved, 0);
    
    if(bytes_recieved < 0 ){
        perror_exit("recv()");
    }
    if(bytes_recieved == 0){
        fprintf(stderr, "Connection closed\n");
        return -1;
    }
    total_recieved += bytes_recieved;
    }   
    return parse_message(buffer, message);
}



void *send_message_thread_func(void *arg){
    thread_args *args = arg;

    while(1){
        msg_data message = dequeue(args->q);

        send_message(args->socket, message);
    }

    return NULL;

}

void *recieve_message_thread_func(void *arg){
    thread_args *args = arg;

    msg_data in_msg;
    msg_data out_msg;

    struct timespec start_time;
    struct timespec end_time;

    long lap_count = 0;
    double total_time = 0.0;

    while(1){
        if(receive_message(args->socket, &in_msg) != 0){
            break;
        }

        if(election(args->node_info, &in_msg, &out_msg) == 1){

            if(args->node_info->is_leader == 1){
                if(in_msg.type == ELECTION_OVER){
                    clock_gettime(CLOCK_MONOTONIC, &start_time);
                }else if( in_msg.type == MESSAGE){
                    clock_gettime(CLOCK_MONOTONIC, &end_time);
                    double elapsed_time = (double)(end_time.tv_sec - start_time.tv_sec) +
                                          (double)(end_time.tv_nsec - start_time.tv_nsec) / 1e9;
                    lap_count++;
                    total_time += elapsed_time;
                    printf("Time taken for message to circulate: %.6f seconds\nNumber of laps: %ld\n Avg: %.6f s\n", 
                            elapsed_time, lap_count, total_time/lap_count);
                    clock_gettime(CLOCK_MONOTONIC, &start_time);
                }
            }

            enqueue(args->q, out_msg);
        }
    }

    return NULL;
}

int main(int argc, char *argv[]){
    if(argc!=4) {
        fprintf(stderr, "Usage %s <local_port> <next_host> <next_port>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    int listen_port = atoi(argv[1]);

    struct sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(listen_port);

    int tcp_listening_socket = socket(AF_INET, SOCK_STREAM, 0);

    if(tcp_listening_socket < 0 ){
        perror_exit("listening_socket()");
    }

    /* server_fd är fildeskriptorn som returnerades från anropet till funktionen socket */
    int reuseaddr=1;
    if (setsockopt(tcp_listening_socket, SOL_SOCKET, SO_REUSEADDR, &reuseaddr,
    sizeof(reuseaddr))==-1) {
    perror("Server Socket: ");
    }

    if(bind(tcp_listening_socket, (struct sockaddr*) &addr, sizeof(addr))){
        perror_exit("bind()");
    }

    listen(tcp_listening_socket, 1);

    int send_socket = connect_to_next_node(argv[2], argv[3]);

    int recieve_socket = accept(tcp_listening_socket, NULL,NULL);

    close(tcp_listening_socket);

    participant_info node_info;
    msg_data out_msg;

    Queue q;
    initialize_queue(&q);

    if(initiate_election(&node_info, listen_port, &out_msg) != 0){
        fprintf(stderr, "Error initiating election\n");
        exit(EXIT_FAILURE);
    }

    enqueue(&q, out_msg);

    pthread_t sender;
    pthread_t receiver;

    thread_args sender_args = {
        .socket = send_socket,
        .q = &q,
        .node_info = &node_info
    };

    thread_args receiver_args = {
        .socket = recieve_socket,
        .q = &q,
        .node_info = &node_info
    };

    pthread_create(&sender, NULL,
               send_message_thread_func, &sender_args);

    pthread_create(&receiver, NULL,
                recieve_message_thread_func, &receiver_args);

    pthread_join(sender, NULL);
    pthread_join(receiver, NULL);

    destroy_queue(&q);

    close(send_socket);
    close(recieve_socket);

    return EXIT_SUCCESS;
}