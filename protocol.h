#include <stdio.h>
#include <stdlib.h>

#define MAX_MSG_SIZE 100

typedef enum{
    ELECTION,
    ELECTION_OVER,
    MESSAGE
}msg_type;

struct msg_data{
    msg_type type;
    char ID[MAX_MSG_SIZE];
}

char parse_message(char *message)