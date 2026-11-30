#ifndef ELECTION_H
#define ELECTION_H
#define MAX_MSG_SIZE 100

typedef struct participant_info{
	char own_ID[MAX_MSG_SIZE];
	char highest_seen_ID[MAX_MSG_SIZE];
	struct addrinfo *next_node;
    int is_participant;
    int is_leader;
	int election_done;
} participant_info;

int election(participant_info *node_info, msg_data *in_msg, msg_data *out_msg);

int initiate_election(participant_info *node_info, int local_port, msg_data *first_msg);

int getFQDN(char *fqdn, size_t n);

#endif