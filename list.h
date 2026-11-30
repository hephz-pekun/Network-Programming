#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_ROOMS 20
#define MAX_DMS 20

struct node {
   char username[30];
   int socket;

   char rooms[MAX_ROOMS][30];
   int roomCount;

   char dms[MAX_DMS][30];
   int dmCount;

   struct node *next;
};


int sharesRoom(struct node *a, struct node *b);
int isDMConnected(struct node *sender, struct node *receiver);

/////////////////// USERLIST //////////////////////////

//insert node at the first location
struct node* insertFirstU(struct node *head, int socket, char *username);

//find a node with given username
struct node* findU(struct node *head, char* username);

struct node* findSocket(struct node *head, int socket);

void createRoom(char *room);
int roomExists(char *room);

void addUserToRoom(struct node *user, char *room);
void removeUserFromRoom(struct node *user, char *room);

void connectDM(struct node *user, char *target);
void disconnectDM(struct node *user, char *target);

void removeUser(struct node **head, int socket);

void printRooms(char *buffer);
void printUsers(char *buffer);