CC = gcc
CFLAGS = -Wall -g -I/usr/include/tirpc
LDFLAGS = -ltirpc
RPCGEN = rpcgen
 
all: client server
 
chat.h chat_clnt.c chat_svc.c chat_xdr.c: chat.x
	$(RPCGEN) chat.x
 
chat_clnt.o: chat_clnt.c chat.h
	$(CC) $(CFLAGS) -c chat_clnt.c
 
chat_svc.o: chat_svc.c chat.h
	$(CC) $(CFLAGS) -c chat_svc.c
 
chat_xdr.o: chat_xdr.c chat.h
	$(CC) $(CFLAGS) -c chat_xdr.c
 
client.o: client.c chat.h
	$(CC) $(CFLAGS) -c client.c
 
chat_server.o: chat_server.c chat.h
	$(CC) $(CFLAGS) -c chat_server.c
 
client: chat_clnt.o chat_xdr.o client.o
	$(CC) $(CFLAGS) -o client chat_clnt.o chat_xdr.o client.o $(LDFLAGS)
 
server: chat_svc.o chat_xdr.o chat_server.o
	$(CC) $(CFLAGS) -o server chat_svc.o chat_xdr.o chat_server.o $(LDFLAGS)
 
clean:
	rm -f *.o client server chat.h chat_clnt.c chat_svc.c chat_xdr.c
