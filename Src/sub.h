#ifndef SUB_H
#define SUB_H

#define MAX_CLIENTS 20
#define MAX_SUBSCRIPTIONS 100

int subscribe(int client_fd, char *key);
int unsubscribe(int client_fd, char *key);
void publish(char *key, char *message, int client_fd);
void remove_subscriptions(int client_fd);

#endif
