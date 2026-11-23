int parse_message(msg_data *message){
    if(memchr(message, '\0', 100) == NULL){
        return -1;
    }

    if(strchr(message, '\r') != NULL){
        return -1;
    }

    char *new_line = strchr(message, '\n')
    if(new_line == NULL){
        return -1;  
    }

    

}


int main(){
    return 0;
}