#ifndef SERVER_H
#define SERVER_H

/* System Header Files */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <signal.h>
#include <sys/wait.h>
#include <netdb.h>
#include <ctype.h>
#include <pthread.h>

/* Local Header Files */
#include "list.h"

#define MAX_READERS 25

#define TRUE 1
#define FALSE 0

#define PORT 8888
#define delimiters " "
#define max_clients 30
#define DEFAULT_ROOM "Lobby"
#define MAXBUFF 2096
#define BACKLOG 2

/* Socket functions */
int get_server_socket();
int start_server(int serv_socket, int backlog);
int accept_client(int serv_sock);

/* Signal handler */
void sigintHandler(int sig_num);

/* Thread function */
void *client_receive(void *ptr);

/* Room functions */
void createRoom(char *room);
int roomExists(char *room);

/* User functions */
struct node *findSocket(struct node *head, int socket);
void removeUser(struct node **head, int socket);

/* Room membership */
void addUserToRoom(struct node *user, char *room);
void removeUserFromRoom(struct node *user, char *room);

/* DM functions */
void connectDM(struct node *user, char *target);
void disconnectDM(struct node *user, char *target);

/* Listing helpers */
void printRooms(char *buffer);
void printUsers(char *buffer);

#endif