cc = gcc
CFLAGS = -Wall -Werror -std=c11

all: udpnode tcpnode

udpnode: udpnode.o protocol.o election.o
	$(CC) $(CFLAGS) udpnode.o protocol.o election.o -o udpnode

tcpnode: tcpnode.o protocol.o election.o
	$(CC) $(CFLAGS) tcpnode.o protocol.o election.o -o tcpnode

udpnode.o: udpnode.c udpnode.h protocol.h election.h
tcpnode.o: tcpnode.c tcpnode.h protocol.h election.h

protocol.o: protocol.c protocol.h
election.o: election.c election.h protocol.h

clean: rm -f *.o udpnode tcpnode

.PHONY: all clean