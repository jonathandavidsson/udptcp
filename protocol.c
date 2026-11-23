int parse_message(char input[100], msg_data *message){
    if(memchr(input, '\0', 100) == NULL){
        return -1;
    }

    if(strchr(input, '\r') != NULL){
        return -1;
    }

    char *new_line = strchr(input, '\n')
    if(new_line == NULL){
        return -1;  
    }

    size_t type_length = (size_t)(new_line - input);
    char *ID_start = new_line + 1;

    if(type_length == 8 && stringcmp(input, 'ELECTION', 8) == 0){
        message->type = ELECTION;
    }else if(type_length == 13 && stringcmp(input, 'ELECTION_OVER', 13) == 0){
        message->type = ELECTION_OVER;
    }else if(type_length == 7 && stringcmp(input, 'MESSAGE', 7) == 0){
        message->type = MESSAGE;
        strncpy(message->ID, ID_start);
        return 0;
    }else{
        return -1;
    }


}


int main(){
    return 0;
}