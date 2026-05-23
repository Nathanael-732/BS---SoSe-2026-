#include "keyValStore.h"
//Die Datenhaltung kann im Speicher z. B. in Arrays und Structs erfolgen.
// ich hielt für sinvoll eine struktur, die Key und value zusamenhält anstatt zwei getrente arrays zu erstellen,
//die nicht einfach zu verwalten wären, wenn ich zum beispiel die function del aufrufen würde, sollte ich vorher wissen zu welchem Value, welche key gehört.

typedef struct keyvalue
{
    char key[256];
    char value[256];
} KeyValue;

//Damit habe n wir ein Paket, das beides enthält.

//Die Datenhaltung kann im Speicher z. B. in Arrays und Structs erfolgen.
//hier dagegen sollen wir ein array verwenden, um unsere

int put(char* key, char* value)
{
    //TODO(Die put() Funktion soll eine Wert (value) mit dem Schlüsselwert (key) hinterlegen.
    //Wenn der Schlüssel bereits vorhanden ist, soll der Wert überschrieben werden. Der Rückgabewert der Funktion könnte Auskunft dazu geben.)
}

int get(char* key, char* res)
{
    //TODO(Die get() Funktion soll einen Schlüsselwert (key) in der Datenhaltung suchen und den hinterlegten Wert (value) zurückgeben.
    //Ist der Wert nicht vorhanden,wird durch einen Rückgabewert <0 darauf aufmerksam gemacht.)
}

int del(char* key)
{
    //TODO(Die del() Funktion soll einen Schlüsselwert suchen und zusammen mit dem Wert aus der Datenhaltung entfernen.)
}
