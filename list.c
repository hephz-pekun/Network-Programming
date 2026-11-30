#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#include "list.h"

#define DEFAULT_ROOM "Lobby"

/* Access global user list declared in server.c */
extern struct node *head;

/******************************
 * ROOM DATA STRUCTURE
 ******************************/

struct room {
    char roomname[30];
    struct room *next;
};

static struct room *roomHead = NULL;

/******************************
 * USER FUNCTIONS
 ******************************/

struct node* insertFirstU(struct node *head,
                          int socket,
                          char *username)
{
    if(findU(head, username) == NULL)
    {
        struct node *link =
            (struct node*)malloc(sizeof(struct node));

        link->socket = socket;

        strcpy(link->username, username);

        link->roomCount = 1;
        strcpy(link->rooms[0], DEFAULT_ROOM);

        link->dmCount = 0;

        link->next = head;
        head = link;
    }
    else
    {
        printf("Duplicate: %s\n", username);
    }

    return head;
}

struct node* findU(struct node *head,
                   char *username)
{
    struct node *current = head;

    if(head == NULL)
        return NULL;

    while(strcmp(current->username,
                 username) != 0)
    {
        if(current->next == NULL)
            return NULL;

        current = current->next;
    }

    return current;
}

struct node* findSocket(struct node *head,
                        int socket)
{
    while(head)
    {
        if(head->socket == socket)
            return head;

        head = head->next;
    }

    return NULL;
}

void removeUser(struct node **head,
                int socket)
{
    struct node *current = *head;
    struct node *previous = NULL;

    while(current)
    {
        if(current->socket == socket)
        {
            if(previous == NULL)
            {
                *head = current->next;
            }
            else
            {
                previous->next = current->next;
            }

            free(current);
            return;
        }

        previous = current;
        current = current->next;
    }
}

/******************************
 * ROOM FUNCTIONS
 ******************************/

int roomExists(char *room)
{
    struct room *current = roomHead;

    while(current)
    {
        if(strcmp(current->roomname,
                  room) == 0)
            return 1;

        current = current->next;
    }

    return 0;
}

void createRoom(char *room)
{
    if(roomExists(room))
        return;

    struct room *newRoom =
        (struct room*)malloc(sizeof(struct room));

    strcpy(newRoom->roomname, room);

    newRoom->next = roomHead;
    roomHead = newRoom;
}

void addUserToRoom(struct node *user,
                   char *room)
{
    int i;

    if(user == NULL)
        return;

    if(!roomExists(room))
        createRoom(room);

    for(i = 0; i < user->roomCount; i++)
    {
        if(strcmp(user->rooms[i], room) == 0)
            return;
    }

    if(user->roomCount < MAX_ROOMS)
    {
        strcpy(user->rooms[user->roomCount],
               room);

        user->roomCount++;
    }
}

void removeUserFromRoom(struct node *user,
                        char *room)
{
    int i;
    int j;

    if(user == NULL)
        return;

    for(i = 0; i < user->roomCount; i++)
    {
        if(strcmp(user->rooms[i],
                  room) == 0)
        {
            for(j = i;
                j < user->roomCount - 1;
                j++)
            {
                strcpy(user->rooms[j],
                       user->rooms[j + 1]);
            }

            user->roomCount--;
            return;
        }
    }
}

/******************************
 * DM FUNCTIONS
 ******************************/

void connectDM(struct node *user,
               char *target)
{
    int i;

    if(user == NULL)
        return;

    for(i = 0; i < user->dmCount; i++)
    {
        if(strcmp(user->dms[i],
                  target) == 0)
        {
            return;
        }
    }

    if(user->dmCount < MAX_DMS)
    {
        strcpy(user->dms[user->dmCount],
               target);

        user->dmCount++;
    }
}

void disconnectDM(struct node *user,
                  char *target)
{
    int i;
    int j;

    if(user == NULL)
        return;

    for(i = 0; i < user->dmCount; i++)
    {
        if(strcmp(user->dms[i],
                  target) == 0)
        {
            for(j = i;
                j < user->dmCount - 1;
                j++)
            {
                strcpy(user->dms[j],
                       user->dms[j + 1]);
            }

            user->dmCount--;
            return;
        }
    }
}

/******************************
 * LISTING FUNCTIONS
 ******************************/

void printRooms(char *buffer)
{
    struct room *current = roomHead;

    strcpy(buffer, "Rooms:\n");

    while(current)
    {
        strcat(buffer, current->roomname);
        strcat(buffer, "\n");

        current = current->next;
    }
}

void printUsers(char *buffer)
{
    struct node *current = head;

    strcpy(buffer, "Users:\n");

    while(current)
    {
        strcat(buffer, current->username);
        strcat(buffer, "\n");

        current = current->next;
    }
}

/******************************
 * MESSAGE ROUTING HELPER
 ******************************/

int sharesRoom(struct node *a,
               struct node *b)
{
    int i;
    int j;

    for(i = 0; i < a->roomCount; i++)
    {
        for(j = 0; j < b->roomCount; j++)
        {
            if(strcmp(a->rooms[i],
                      b->rooms[j]) == 0)
            {
                return 1;
            }
        }
    }

    return 0;
}

int isDMConnected(struct node *sender,
                  struct node *receiver)
{
    int i;

    for(i = 0; i < sender->dmCount; i++)
    {
        if(strcmp(sender->dms[i],
                  receiver->username) == 0)
        {
            return 1;
        }
    }

    return 0;
}