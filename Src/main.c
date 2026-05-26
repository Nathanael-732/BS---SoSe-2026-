#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <math.h>

#include <sys/socket.h>
#include <arpa/inet.h>

#include "main.h"
#include "keyValStore.h"

#define PORT 5678

int main(void) {
    int server_fd;
    int client_fd;

    struct sockaddr_in server_addr;

    char buffer[1024];

    //Socket erstellen
    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    //Server konfigurieren
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    //Binden
    bind(server_fd,
         (struct sockaddr *) &server_addr,
         sizeof(server_addr));

    //Auf Verbindungen warten
    listen(server_fd, 5);

    printf("Server listening on port %d\n", PORT);
    printf("Buffer Size: %lu\n", sizeof(buffer));

    //Client akzeptieren
    client_fd = accept(server_fd, NULL, NULL);

    printf("Client connected \n");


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

            char res[MAX_VAL_LEN];

            int back = get(arg1, res);
            printf("%d\n",back);
            printf("Client requested Value of Key %s\nValue is %s\n", &buffer[4],res);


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

            char answer[1024] = "Empty";

            int back = put(arg1, arg2);
            printf("Client changed Value of Key %s\nValue is now %s\r\n", arg1,arg2);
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
            send(client_fd, answer, strlen(answer), 0);

        }

        if (strncmp(command, "DEL", 3) == 0) {

            char answer[1024] = "Empty";

            int back = del(arg1);
            printf("Client deleted Value of Key %s\r\n", arg1);
            switch (back) {
                case 0: {
                    sprintf(answer, ">PUT:%s:key_deleted\r\n", arg1);
                    break;
                }
                case -1: {
                    sprintf(answer, ">PUT:%s:key_nonexistent\r\n", arg1);
                    break;
                }
                default: {
                    strcpy(answer, ">ERROR\r\n");
                }
            }
            send(client_fd, answer, strlen(answer), 0);

        }



        //Quit?
        if (strncmp(command, "QUIT", 4) == 0) {
            send(client_fd, ">Server Closing...\r\n", 18, 0);
            break;
        }
    }

    close(client_fd);
    close(server_fd);

    return 0;
}
