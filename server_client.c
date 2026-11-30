#include "server.h"

#define DEFAULT_ROOM "Lobby"

/* USE THESE LOCKS AND COUNTER TO SYNCHRONIZE */
extern int numReaders;
extern pthread_mutex_t rw_lock;
extern pthread_mutex_t mutex;

extern struct node *head;

extern const char *server_MOTD;

char *trimwhitespace(char *str)
{
    char *end;

    while(isspace((unsigned char)*str))
        str++;

    if(*str == 0)
        return str;

    end = str + strlen(str) - 1;

    while(end > str && isspace((unsigned char)*end))
        end--;

    end[1] = '\0';

    return str;
}

void *client_receive(void *ptr)
{
    int client = *(int *)ptr;

    int received;
    int i;

    char buffer[MAXBUFF];
    char sbuffer[MAXBUFF];
    char tmpbuf[MAXBUFF];
    char cmd[MAXBUFF];

    char username[20];

    char *arguments[80];

    struct node *currentUser;

    send(client,
         server_MOTD,
         strlen(server_MOTD),
         0);

    sprintf(username, "guest%d", client);

    pthread_mutex_lock(&rw_lock);

    head = insertFirstU(head,
                        client,
                        username);

    pthread_mutex_unlock(&rw_lock);

    while(1)
    {
        if((received = read(client,
                            buffer,
                            MAXBUFF - 1)) > 0)
        {
            buffer[received] = '\0';

            strcpy(cmd, buffer);
            strcpy(sbuffer, buffer);

            arguments[0] = strtok(cmd, delimiters);

            i = 0;

            while(arguments[i] != NULL)
            {
                arguments[++i] =
                    strtok(NULL, delimiters);

                if(arguments[i - 1] != NULL)
                {
                    strcpy(arguments[i - 1],
                           trimwhitespace(arguments[i - 1]));
                }
            }

            if(arguments[0] == NULL)
                continue;

            /**************************
             * CREATE ROOM
             **************************/
            if(strcmp(arguments[0], "create") == 0)
            {
                pthread_mutex_lock(&rw_lock);

                createRoom(arguments[1]);

                sprintf(buffer,
                        "Room %s created\nchat>",
                        arguments[1]);

                pthread_mutex_unlock(&rw_lock);

                send(client,
                     buffer,
                     strlen(buffer),
                     0);
            }

            /**************************
             * JOIN ROOM
             **************************/
            else if(strcmp(arguments[0], "join") == 0)
            {
                pthread_mutex_lock(&rw_lock);

                currentUser =
                    findSocket(head, client);

                if(currentUser)
                {
                    addUserToRoom(currentUser,
                                  arguments[1]);

                    sprintf(buffer,
                            "Joined room %s\nchat>",
                            arguments[1]);
                }

                pthread_mutex_unlock(&rw_lock);

                send(client,
                     buffer,
                     strlen(buffer),
                     0);
            }

            /**************************
             * LEAVE ROOM
             **************************/
            else if(strcmp(arguments[0], "leave") == 0)
            {
                pthread_mutex_lock(&rw_lock);

                currentUser =
                    findSocket(head, client);

                if(currentUser)
                {
                    removeUserFromRoom(currentUser,
                                       arguments[1]);

                    sprintf(buffer,
                            "Left room %s\nchat>",
                            arguments[1]);
                }

                pthread_mutex_unlock(&rw_lock);

                send(client,
                     buffer,
                     strlen(buffer),
                     0);
            }

            /**************************
             * CONNECT USER DM
             **************************/
            else if(strcmp(arguments[0], "connect") == 0)
            {
                pthread_mutex_lock(&rw_lock);

                currentUser =
                    findSocket(head, client);

                if(currentUser)
                {
                    struct node *targetUser;

                    targetUser =
                        findU(head,
                              arguments[1]);

                    if(targetUser)
                    {
                        connectDM(currentUser,
                                  targetUser->username);

                        connectDM(targetUser,
                                  currentUser->username);

                        sprintf(buffer,
                                "Connected to %s\nchat>",
                                targetUser->username);
                    }
                    else
                    {
                        sprintf(buffer,
                                "User not found\nchat>");
                    }
                }

                pthread_mutex_unlock(&rw_lock);

                send(client,
                     buffer,
                     strlen(buffer),
                     0);
            }

            /**************************
             * DISCONNECT USER DM
             **************************/
            else if(strcmp(arguments[0], "disconnect") == 0)
            {
                pthread_mutex_lock(&rw_lock);

                currentUser =
                    findSocket(head, client);

                if(currentUser)
                {
                    struct node *targetUser;

                    targetUser =
                        findU(head,
                              arguments[1]);

                    if(targetUser)
                    {
                        disconnectDM(currentUser,
                                     targetUser->username);

                        disconnectDM(targetUser,
                                     currentUser->username);

                        sprintf(buffer,
                                "Disconnected from %s\nchat>",
                                targetUser->username);
                    }
                    else
                    {
                        sprintf(buffer,
                                "User not found\nchat>");
                    }
                }

                pthread_mutex_unlock(&rw_lock);

                send(client,
                     buffer,
                     strlen(buffer),
                     0);
            }

            /**************************
             * LIST ROOMS
             **************************/
            else if(strcmp(arguments[0], "rooms") == 0)
            {
                buffer[0] = '\0';

                pthread_mutex_lock(&mutex);

                numReaders++;

                if(numReaders == 1)
                    pthread_mutex_lock(&rw_lock);

                pthread_mutex_unlock(&mutex);

                printRooms(buffer);

                pthread_mutex_lock(&mutex);

                numReaders--;

                if(numReaders == 0)
                    pthread_mutex_unlock(&rw_lock);

                pthread_mutex_unlock(&mutex);

                strcat(buffer, "\nchat>");

                send(client,
                     buffer,
                     strlen(buffer),
                     0);
            }

            /**************************
             * LIST USERS
             **************************/
            else if(strcmp(arguments[0], "users") == 0)
            {
                buffer[0] = '\0';

                pthread_mutex_lock(&mutex);

                numReaders++;

                if(numReaders == 1)
                    pthread_mutex_lock(&rw_lock);

                pthread_mutex_unlock(&mutex);

                printUsers(buffer);

                pthread_mutex_lock(&mutex);

                numReaders--;

                if(numReaders == 0)
                    pthread_mutex_unlock(&rw_lock);

                pthread_mutex_unlock(&mutex);

                strcat(buffer, "\nchat>");

                send(client,
                     buffer,
                     strlen(buffer),
                     0);
            }

            /**************************
             * LOGIN
             **************************/
            else if(strcmp(arguments[0], "login") == 0)
            {
                pthread_mutex_lock(&rw_lock);

                currentUser =
                    findSocket(head, client);

                if(currentUser)
                {
                    strcpy(currentUser->username,
                           arguments[1]);

                    sprintf(buffer,
                            "Logged in as %s\nchat>",
                            arguments[1]);
                }

                pthread_mutex_unlock(&rw_lock);

                send(client,
                     buffer,
                     strlen(buffer),
                     0);
            }

            /**************************
             * HELP
             **************************/
            else if(strcmp(arguments[0], "help") == 0)
            {
                sprintf(buffer,
                        "login <username>\n"
                        "create <room>\n"
                        "join <room>\n"
                        "leave <room>\n"
                        "users\n"
                        "rooms\n"
                        "connect <user>\n"
                        "disconnect <user>\n"
                        "logout\n");

                strcat(buffer, "\nchat>");

                send(client,
                     buffer,
                     strlen(buffer),
                     0);
            }

            /**************************
             * EXIT / LOGOUT
             **************************/
            else if(strcmp(arguments[0], "exit") == 0 ||
                    strcmp(arguments[0], "logout") == 0)
            {
                pthread_mutex_lock(&rw_lock);

                removeUser(&head, client);

                pthread_mutex_unlock(&rw_lock);

                close(client);

                pthread_exit(NULL);
            }

            /**************************
             * CHAT MESSAGE
             **************************/
            else
            {
                struct node *sender;

                sender =
                    findSocket(head,
                               client);

                if(sender == NULL)
                    continue;

                sprintf(tmpbuf,
                        "\n::%s> %s\nchat>",
                        sender->username,
                        sbuffer);

                strcpy(sbuffer,
                       tmpbuf);

                pthread_mutex_lock(&mutex);

                numReaders++;

                if(numReaders == 1)
                    pthread_mutex_lock(&rw_lock);

                pthread_mutex_unlock(&mutex);

                currentUser = head;

                while(currentUser != NULL)
                {
                    if(currentUser->socket != client &&
                       (sharesRoom(sender,
                                   currentUser) ||
                        isDMConnected(sender,
                                      currentUser)))
                    {
                        send(currentUser->socket,
                             sbuffer,
                             strlen(sbuffer),
                             0);
                    }

                    currentUser = currentUser->next;
                }

                pthread_mutex_lock(&mutex);

                numReaders--;

                if(numReaders == 0)
                    pthread_mutex_unlock(&rw_lock);

                pthread_mutex_unlock(&mutex);
            }

            memset(buffer,
                   0,
                   sizeof(buffer));
        }
    }

    return NULL;
}