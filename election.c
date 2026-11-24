#define _DEFAULT_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include "protocol.h"
#include "election.h"

int getFQDN(char *fqdn, size_t n){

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

int election(participant_info *node_info, msg_data *in_msg, msg_data *out_msg){
	if(in_msg->type == ELECTION){
		int cmp = strcmp(in_msg->ID, node_info->own_ID);
		if(cmp > 0){
			node_info->is_participant = 1;
			strcpy(node_info->highest_seen_ID, in_msg->ID);
			*out_msg = *in_msg;
			return 1;
		}else if(cmp < 0){
			if(node_info->is_participant == 1){
				return 0;
			}

			node_info->is_participant = 1;
			out_msg->type = ELECTION;
			strcpy(out_msg->ID, node_info->own_ID);
			return 1;
		}else{
			node_info->is_leader = 1;
			node_info->is_participant = 0;
			out_msg->type = ELECTION_OVER;
			strcpy(out_msg->ID, node_info->own_ID);
			return 1;
		}
	}
	if(in_msg->type == ELECTION_OVER){
		node_info->is_participant = 0;
		node_info->election_done = 1;
		if(strcmp(in_msg->ID, node_info->own_ID) == 0){
			out_msg->type = MESSAGE;
			strcpy(out_msg->ID, "Message");
			return 1;
		}
		*out_msg = *in_msg;
		return 1;
	}
	if(in_msg->type == MESSAGE){
		*out_msg = *in_msg;
		return 1;
	}
	return 0;
}

int initiate_election(participant_info *node_info, int local_port, msg_data *first_msg){
	char fqdn[256];
	if(getFQDN(fqdn, sizeof(fqdn)) != 0){
		return -1;
	}

	snprintf(node_info->own_ID, MAX_MSG_SIZE, "%s,%d", fqdn, local_port);
	strcpy(node_info->highest_seen_ID, node_info->own_ID);
	node_info->is_participant = 1;
	node_info->is_leader = 0;
	node_info->election_done = 0;

	first_msg->type = ELECTION;
	strcpy(first_msg->ID, node_info->own_ID);
	
	return 0;
}