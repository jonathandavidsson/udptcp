cc = gcc
CFLAGS = -Wall -Werror -std=c11 -pthread

all: udpnode tcpnode

udpnode: udpnode.o protocol.o election.o
	$(CC) $(CFLAGS) udpnode.o protocol.o election.o -o udpnode

tcpnode: tcpnode.o protocol.o election.o queue.o
	$(CC) $(CFLAGS) tcpnode.o protocol.o election.o queue.o -o tcpnode

udpnode.o: udpnode.c udpnode.h protocol.h election.h
tcpnode.o: tcpnode.c tcpnode.h protocol.h election.h queue.h

protocol.o: protocol.c protocol.h
election.o: election.c election.h protocol.h
queue.o: queue.c queue.h protocol.h

clean: 
	rm -f *.o udpnode tcpnode

.PHONY: all clean