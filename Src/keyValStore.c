//
// Created by Nutzer on 19.05.2026.
//

#include "keyValStore.h"

#include <string.h>
#include <stdio.h>



//Struktur erstellen
typedef struct {
    char key[MAX_KEY_LEN];
    char value[MAX_VAL_LEN];
    int used;
} Entry;

//Erstellen Datenbank
Entry database[MAX_ENTRIES];

//put-Funktion
//Rückgabewerte:
// 1 für neuen Eintrag erstellt
// 2 für Eintrag überschrieben
// -1 für Fehler oder Datenbank voll
int put(char *key, char *value) {
    //prüfen ob key bereits existiert
    for (int i = 0; i < MAX_ENTRIES; i++) {
        if (database[i].used && strcmp(database[i].key, key) == 0) {
            strncpy(database[i].value, value, MAX_VAL_LEN - 1);
            database[i].value[MAX_VAL_LEN - 1] = '\0';

            return 2;
        }
    }

    // Freien Platz suchen
    for (int i = 0; i < MAX_ENTRIES; i++) {
        if (!database[i].used) {
            strncpy(database[i].key, key, MAX_KEY_LEN - 1);
            database[i].key[MAX_KEY_LEN - 1] = '\0';

            strncpy(database[i].value, value, MAX_VAL_LEN - 1);
            database[i].value[MAX_VAL_LEN - 1] = '\0';

            database[i].used = 1;

            return 1;
        }
    }

    // Fehler - der Code sollte nicht hier ankommen
    return -1;
}

//get-Funktion
//Rückgabewerte:
// 0 für gefunden
// -1 für nicht gefunden
int get(const char *key, char *res) {
    for (int i = 0; i < MAX_ENTRIES; i++) {
        printf("%d:%s:%s:%d , %s , %d\n",i, database[i].key, database[i].value, database[i].used, key, strcmp(database[i].key, key));
        if (database[i].used && strcmp(database[i].key, key) == 0) {
            strcpy(res, database[i].value);
            return 0;
        }
    }

    return -1;
}

//del-Funktion
//Rückgabewerte:
// 0 für erfolgreich gelöscht
// -1 für nicht gefunden
int del(char *key) {
    for (int i = 0; i < MAX_ENTRIES; i++) {
        if (database[i].used && strcmp(database[i].key, key) == 0) {
            database[i].used = 0;
            return 0;
        }
    }
    return -1;
}

int parsestr(const char *str, char res[][MAX_KEY_LEN], const char delim) {
    int tokens = 1;
    for (int i = 0; i < strlen(str); i++) {
        if (str[i] == delim) {
            tokens++;
        }
    }

    char current[MAX_KEY_LEN];
    int len = 0;
    for (int i = 0; i < tokens; i++) {
        strcpy(current, str + len);

        strcpy(res[i], strtok( current, &delim));
        len += strlen(res[i])+1;
    }



    return 0;
}

/*
int main() {
    char key[MAX_KEY_LEN] = "HALLO:TEST:ZWEI";
    char res[][MAX_KEY_LEN] = {"","",""};

    parsestr(key,res,':');

    for (int i = 0; i < 3; i++) {
        printf("%s\n", res[i]);
    }

    return 0;
}
*/