#ifndef KEYVALSTORE_H
#define KEYVALSTORE_H

#define MAX_ENTRIES 100
#define MAX_KEY_LEN 50
#define MAX_VAL_LEN 100

int put(char* key, char* value);
int get(const char* key, char* res);
int del(char* key);
int parsestr(const char *str, char res[][MAX_KEY_LEN], char delim);

#endif
