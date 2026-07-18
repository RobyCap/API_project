#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>

#define hashmap_max 50

/*hash map portate*/
typedef struct portata{
    char *key;
    struct portata *next;
} portata;

typedef struct hashmap{
    portata **portate;

}hasmap;

/*preferenze clienti*/

/*lista clienti*/

/*lista clienti ordinata*/


/********************************dichiarazione funzioni********************************/

/*gestione hash*/
// funzione dbj2 di hashing
unsigned long hash(char *str) {

        unsigned long hash = 5381;
        int c;
        while ((c = *str++))
            hash = ((hash << 5) + hash) + c; 
        return hash % hashmap_max;

}


int main(int argc, char const *argv[])
{

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        fprintf(stderr, "errore di apertura del file '%s'\n", argv[1]);
        return 0;
    }

    else {
        printf("File aperto correttamente\n");
    }

    





    /*elimina heap*/
    fclose(fp);
    return 0;
}


/*funzioni*/