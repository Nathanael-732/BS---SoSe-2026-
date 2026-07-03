#include <string.h>
#include "sub.h"

#include <stdio.h>
#include <sys/socket.h>

#include "keyValStore.h"


//Struktur erstellen
typedef struct {
    int client_fd;
    char key[MAX_KEY_LEN];
    int active;
} Subscription;

Subscription subscriptions[MAX_SUBSCRIPTIONS];

//subscribe Methode:
// liest client_fd und key ein und speichert die beiden in subscriptions
//Rückgabewerte:
// 0 für erfolgreiche Abspeicherung
// -1 für Fehler z.B. Array voll
int subscribe(int client_fd, char *key) {
    for (int i=0; i<MAX_SUBSCRIPTIONS; i++) {
        if (!subscriptions[i].active) {
            subscriptions[i].active = 1;
            subscriptions[i].client_fd = client_fd;
            strcpy(subscriptions[i].key, key);

            return 0;
        }
    }
    return -1;
}

int unsubscribe(int client_fd, char *key) {
    for (int i=0; i<MAX_SUBSCRIPTIONS; i++) {
        if (subscriptions[i].active == 1
            && subscriptions[i].client_fd == client_fd
            && strcmp(subscriptions[i].key, key) == 0) {

            subscriptions[i].active = 0;

            return 0;
        }
    }
    return -1;
}

void publish(char *key, char *message, int sender_fd) {

    for (int i=0; i<MAX_SUBSCRIPTIONS; i++) {
        if (subscriptions[i].active == 1
            && subscriptions[i].client_fd != sender_fd
            && strcmp(subscriptions[i].key, key) == 0) {

            send(subscriptions[i].client_fd, message, strlen(message),0);
        }
    }
}

void remove_subscriptions(int client_fd) {
    for (int i=0; i<MAX_SUBSCRIPTIONS; i++) {
        if (subscriptions[i].active
            && subscriptions[i].client_fd == client_fd) {

            subscriptions[i].active = 0;
        }
    }
}