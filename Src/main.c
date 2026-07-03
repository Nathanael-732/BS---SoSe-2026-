#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <math.h>
#include <pthread.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#include "main.h"
#include "keyValStore.h"
#include "sub.h"

#define PORT 5678

void* client_handler(void* arg) {
    int client_fd = *(int*)arg;
    free(arg);


    char buffer[1024];

    pthread_mutex_t db_mutex = PTHREAD_MUTEX_INITIALIZER;
    pthread_mutex_t sub_mutex = PTHREAD_MUTEX_INITIALIZER;

    int transactionOwner = -1;
    while (1) {
        //Reset Buffer
        for (int i=0;i<sizeof(buffer);i++) {
            buffer[i] = '\0';
        }

        //Nachricht empfangen
        int n = 0;
        do {
            recv(client_fd, &buffer[n], sizeof(buffer) - n, 0);
            if (buffer[n] == '\b') {
                if (n==0) {
                    n=-1;
                } else {
                    n=n-2;
                }
            }
            n++;
        } while (buffer[n - 1] != '\r');
        printf("-------------------------------------\n\nEmpfangen: %s\n", buffer);

        for (int i = 0; i < sizeof(buffer); i++) {
            if (buffer[i]=='\r') {
                buffer[i] = '\0';
            }
        }

        //Argumente erkennen
        char command[8];
        char arg1[(int)fmax(MAX_KEY_LEN,MAX_VAL_LEN)];
        char arg2[(int)fmax(MAX_KEY_LEN,MAX_VAL_LEN)];
        char tmp[][MAX_KEY_LEN] = {"","",""};
        parsestr(buffer,tmp,' ');
        strcpy(command,tmp[0]);
        strcpy(arg1,tmp[1]);
        strcpy(arg2,tmp[2]);


        //Befehle erkennen
        if (strncmp(command, "GET", 3) == 0) {

            char answer[1024] = "Empty";
            int back = -2;

            char res[MAX_VAL_LEN];
            if (transactionOwner == client_fd) {
                back = get(arg1, res);
            } else {
                pthread_mutex_lock(&db_mutex);
                back = get(arg1, res);
                pthread_mutex_unlock(&db_mutex);
            }
            printf("%d\n",back);
            printf("Client with ID %i requested Value of Key %s\nValue is %s\n", client_fd, &buffer[4],res);


            switch (back) {
                case 0: {
                    sprintf(answer, ">GET:%s:%s\r\n", arg1, res);
                    printf("case 0\n");
                    break;
                }
                case -1: {
                    sprintf(answer, ">GET:%s:key_nonexistent\r\n",arg1);
                    printf("case -1\n");
                    break;
                }
                default: {
                    strcpy(answer, ">ERROR\r\n");
                }
            }

            send(client_fd, answer, strlen(answer), 0);
        }

        if (strncmp(command, "PUT", 3) == 0) {

            int back = -2;
            char answer[1024] = "Empty";

            if (transactionOwner == client_fd) {
                back = put(arg1, arg2);
            } else {
                pthread_mutex_lock(&db_mutex);
                back = put(arg1, arg2);
                pthread_mutex_unlock(&db_mutex);
            }

            printf("Client with ID %i changed Value of Key %s\nValue is now %s\r\n", client_fd, arg1,arg2);
            switch (back) {
                case 1: {
                    sprintf(answer, ">PUT:%s:%s\r\n", arg1, arg2);
                    break;
                }
                case 2: {
                    sprintf(answer, ">PUT:%s:%s\r\n", arg1, arg2);
                    break;
                }
                case -1: {
                    sprintf(answer, ">PUT:%s:error_or_Database_full\r\n", arg1);
                    break;
                }
                default: {
                    strcpy(answer, ">ERROR\r\n");
                }
            }
            pthread_mutex_lock(&sub_mutex);
            publish(arg1, answer, client_fd);
            pthread_mutex_unlock(&sub_mutex);
            send(client_fd, answer, strlen(answer), 0);

        }

        if (strncmp(command, "DEL", 3) == 0) {

            int back = -2;
            char answer[1024] = "Empty";

            if (transactionOwner == client_fd) {
                back = del(arg1);
            } else {
                pthread_mutex_lock(&db_mutex);
                back = del(arg1);
                pthread_mutex_unlock(&db_mutex);
            }


            printf("Client with ID %i deleted Value of Key %s\r\n", client_fd, arg1);
            switch (back) {
                case 0: {
                    sprintf(answer, ">DEL:%s:key_deleted\r\n", arg1);
                    break;
                }
                case -1: {
                    sprintf(answer, ">DEL:%s:key_nonexistent\r\n", arg1);
                    break;
                }
                default: {
                    strcpy(answer, ">ERROR\r\n");
                }
            }
            pthread_mutex_lock(&sub_mutex);
            publish(arg1, answer, client_fd);
            pthread_mutex_unlock(&sub_mutex);

            send(client_fd, answer, strlen(answer), 0);

        }

        if (strncmp(command, "BEG", 3) == 0) {
            pthread_mutex_lock(&db_mutex);
            transactionOwner = client_fd;

            printf("Client with ID %i now holds exclusive access on databank\r\n", client_fd);

            send(client_fd, "OK\r\n", 4, 0);
        }

        if (strncmp(command, "END", 3) == 0) {
            transactionOwner = -1;
            pthread_mutex_unlock(&db_mutex);

            printf("Client with ID %i ended exclusive access on databank\r\n", client_fd);

            send(client_fd, "OK\r\n", 4, 0);
        }

        if (strncmp(command, "SUB", 3) == 0) {
            int back = -2;
            char answer[1024] = "Empty";

            pthread_mutex_lock(&sub_mutex);
            back = subscribe(client_fd, arg1);
            pthread_mutex_unlock(&sub_mutex);
            printf("Client with ID %i subscribed Key %s\r\n",client_fd, arg1);
            switch (back) {
                case 0: {
                    sprintf(answer, ">SUB:%s:subscription_successful\r\n", arg1);
                    break;
                }
                case -1: {
                    sprintf(answer, ">SUB:%s:ERROR\r\n", arg1);
                    break;
                }
                default: {
                    strcpy(answer, ">ERROR\r\n");
                }
            }
            send(client_fd, answer, strlen(answer), 0);
            char value[MAX_VAL_LEN];

            if (get(arg1,value) == 0) {
                sprintf(answer,">GET:%s:%s",arg1,value);
                send(client_fd,answer,strlen(answer),0);
            }

        }

        if (strncmp(command, "UNSUB", 5) == 0) {
            int back = -2;
            char answer[1024] = "Empty";

            pthread_mutex_lock(&sub_mutex);
            back = unsubscribe(client_fd, arg1);
            pthread_mutex_unlock(&sub_mutex);

            printf("Client with ID %i unsubscribed Key %s\r\n",client_fd, arg1);
            switch (back) {
                case 0: {
                    sprintf(answer, ">UNSUB:%s:unsubscription_successful\r\n", arg1);
                    break;
                }
                case -1: {
                    sprintf(answer, ">UNSUB:%s:ERROR\r\n", arg1);
                    break;
                }
                default: {
                    strcpy(answer, ">ERROR\r\n");
                }
            }
            send(client_fd, answer, strlen(answer), 0);
        }

        if (strncmp(command, "QUIT", 4) == 0) {
            if (transactionOwner == client_fd) {
                transactionOwner = -1;
                pthread_mutex_unlock(&db_mutex);
                printf("Client with ID %i closed connection revoking exclusive Access on databank\r\n", client_fd);

            } else {
                printf("Client with ID %i closed connection\r\n", client_fd);
            }
            pthread_mutex_lock(&sub_mutex);
            remove_subscriptions(client_fd);
            pthread_mutex_unlock(&sub_mutex);

            send(client_fd, ">Closing Connection...\r\n", 24, 0);


            break;
        }
    }
    printf("Client getrennt");

    close(client_fd);

    return NULL;
}

int main() {
    int server_fd;

    struct sockaddr_in server_addr;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr));

    listen(server_fd, 5);

    printf("Server wartet auf Verbindung unter Port: %d\n", PORT);

    while (1) {
        int client_fd = accept(server_fd, NULL, NULL);

        printf("Client verbunden\r\n");

        pthread_t thread;

        int* client_ptr = malloc(sizeof(int));
        *client_ptr = client_fd;

        pthread_create(&thread, NULL, client_handler, client_ptr);
    }

    close(server_fd);

    return 0;
}