#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>

/*dichiarazione funzioni*/

/*lista portate*/

/*lista clienti*/

int main(int argc, char const *argv[])
{
    /*Da rimuovere*/
    if (argc < 2) {
        fprintf(stderr, "non hai passato il file");
        return 0;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        fprintf(stderr, "errore di apertura del file '%s'\n", argv[1]);
        return 0;
    }

    else {
        printf("File aperto correttamente\n");
    }




    fclose(fp);
    return 0;
}


/*funzioni*/