#include <stdio.h>
#include <string.h>
#include "protocol.h"

int parse_message(char input[100], msg_data *message){
    if(memchr(input, '\0', 100) == NULL){
        return -1;
    }

    if(strchr(input, '\r') != NULL){
        return -1;
    }

    char *new_line = strchr(input, '\n');
    if(new_line == NULL){
        return -1;  
    }

    size_t type_length = (size_t)(new_line - input);
    char *ID_start = new_line + 1;

    if(type_length == 8 && strncmp(input, "ELECTION", 8) == 0){
        message->type = ELECTION;
    }else if(type_length == 13 && strncmp(input, "ELECTION_OVER", 13) == 0){
        message->type = ELECTION_OVER;
    }else if(type_length == 7 && strncmp(input, "MESSAGE", 7) == 0){
        message->type = MESSAGE;
        strcpy(message->ID, ID_start);
        return 0;
    }else{
        return -1;
    }

    char *second_new_line = strchr(ID_start, '\n');
    if(second_new_line == NULL || second_new_line == ID_start){
        return -1;
    }

    size_t ID_length = (second_new_line - ID_start);
    memcpy(message->ID, ID_start, ID_length);

    message->ID[ID_length] = '\0';

    return 0;
}

int pack_message(char output[100], msg_data *message){
    memset(output, 0, MAX_MSG_SIZE);
    
    if(strchr(message->ID, '\r') != NULL){
        return -1;
    }

    int written = -1;

    switch(message->type){
        case ELECTION:
            written = snprintf(output, 100, "ELECTION\n%s\n", message->ID);
            break;
        case ELECTION_OVER:
            written = snprintf(output, 100, "ELECTION_OVER\n%s\n", message->ID);
            break;
        case MESSAGE:
            written = snprintf(output, 100, "MESSAGE\n%s", message->ID);
            break;
        default: 
            return -1;
    }

    if(written < 0 || written >= 100){
        return -1;
    }
               
    return 0;
}