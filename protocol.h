#ifndef PROTOCOL_H
#define PROTOCOL_H

#define MAX_MSG_SIZE 100

typedef enum{
    ELECTION,
    ELECTION_OVER,
    MESSAGE
}msg_type;

typedef struct msg_data{
    msg_type type;
    char ID[MAX_MSG_SIZE];
}msg_data;

int parse_message(char *input[MAX_MSG_SIZE], msg_data *message);

int pack_message(char *output[MAX_MSG_SIZE], msg_data *message);

#endif