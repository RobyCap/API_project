#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>

#define hashmap_max 50

/*COSE DA MODIFICARE
1. togliere i prev e creare un array dinamico di clienti

*/


/*hash map portate*/
typedef struct portata{
    char *key;
    struct portata *next;
} portata;

typedef struct hashmap{
    portata **buckets;

}hashmap;


/*lista clienti*/
typedef struct clienti{
    portata *pref;
    int num;
    struct clienti *prev;
    struct clienti *next;
    struct clienti_ord *rif;
}clienti;

/*lista ordinata con riferimenti*/
typedef struct clienti_ord{
    clienti *rif;
    struct clienti_ord *prev;
    struct clienti_ord *next;
}clienti_ord;

typedef struct gestisci_liste{
    clienti *n_ord;
    clienti_ord *ord;
    clienti *last;
}gestisci_liste;

/*****funzioni di stampa****** */

void print_hashmap(hashmap *map){
    for (unsigned int bucket = 0; bucket < hashmap_max; bucket++){
        portata *curr = map->buckets[bucket];
        printf("bucket %u:", bucket);
        if (curr == NULL){
            printf(" vuoto\n");
            continue;
        }
        printf("\n");
        while (curr){
            printf("  -> %s\n", curr->key);
            curr = curr->next;
        }
    }

  
}

void print_portate(portata *head){
    portata *curr = head;
    while (curr){
        if (curr->key)
            printf("%s", curr->key);
        else
            printf("(null)");
        if (curr->next)
            printf(" -> ");
        curr = curr->next;
    }
}

void print_lista_clienti(clienti *head){
    if (head == NULL){
        printf("Lista clienti vuota\n");
        return;
    }
    clienti *curr = head;
    int idx = 0;
    while (curr != NULL){
        printf("Cliente %d: num=%d\n", idx, curr->num);
        if (curr->pref){
            printf("  Portate: ");
            print_portate(curr->pref);
            printf("\n");
        } else {
            printf("  Portate: nessuna\n");
        }
        curr = curr->next;
        idx++;
    }
}

void print_lista_clienti_ord(clienti_ord *head){
    if (head == NULL){
        printf("Lista ordinata vuota\n");
        return;
    }
    clienti_ord *curr = head;
    int idx = 0;
    while (curr){
        printf("Ordinamento %d: num=%d", idx,
               curr->rif ? curr->rif->num : -1);
        if (curr->rif && curr->rif->pref){
            printf(" portate=");
            print_portate(curr->rif->pref);
        }
        printf("\n");
        curr = curr->next;
        idx++;
    }
}

void print_gestisci_liste(gestisci_liste *liste){
    if (liste == NULL){
        printf("Nessuna lista da stampare\n");
        return;
    }
    printf("----- lista clienti originali -----\n");
    print_lista_clienti(liste->n_ord);
    printf("----- lista clienti ordinata -----\n");
    print_lista_clienti_ord(liste->ord);
}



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

//funzione per creare la mappa
hashmap *create(){

    hashmap *map = (hashmap*)malloc(sizeof(hashmap));
    map->buckets = (portata**)calloc(hashmap_max, sizeof(portata*));
    return map;
    
}


//funzione per inserire nella mappa
void insert(hashmap *map, char *key){
    unsigned int idx;
    portata *new_portata, *curr;
    new_portata = (portata*)malloc(sizeof(portata));
    new_portata->key = strdup(key);

    idx = hash(key);
    curr = map->buckets[idx];
    new_portata->next = curr;
    map->buckets[idx] = new_portata;
    free(key);
}


//funzione per cercare nella mappa
bool search(hashmap *map, char *key){

    unsigned int idx = hash(key);
    portata *curr = map->buckets[idx];

    while (curr != NULL){
        if(strcmp(curr->key, key) == 0){
            return true;
        }
        curr = curr->next;
    }
    return false;
}

//funzione per svuotare la mappa
void free_map(hashmap *map){
    if (map == NULL) return;
    portata *curr = NULL, *tmp = NULL;
    for (int i = 0; i < hashmap_max; i++)
    {
        curr = map->buckets[i];
        while (curr != NULL)
        {
            tmp = curr;
            curr = curr->next;
            free(tmp->key);
            free(tmp);
        }
    }
    free(map->buckets);
    free(map);
}

/********************************dichiarazione ALTRE funzioni********************************/
/*funzioni delle liste*/
char *leggi_din(){
    int alloca_max = 32;
    int lung = 0;
    char *buff = malloc(alloca_max);
    int c;

    if (buff == NULL)
        return NULL;
    while ((c = fgetc(stdin)) != '\n' && c != EOF){
        if (lung + 1 >= alloca_max){
            alloca_max *= 2;
            char *nuovo = realloc(buff, alloca_max);
            if (nuovo == NULL){
                free(buff);
                return NULL;
            }
            buff = nuovo;
        }
        buff[lung++] = (char)c;
    }
    if (c == EOF) {
        free(buff);
        return NULL;
    }
    buff[lung] = '\0';
    char *buff_esatto = realloc(buff, lung + 1);
    return buff_esatto ? buff_esatto : buff;
}

clienti *crea_nodo_n(){
    clienti *node;
    node = (clienti*)malloc(sizeof(clienti));
    node->next = NULL;
    node->pref = NULL;
    node->prev = NULL;
    node->num = 0;
    return node;
}
clienti_ord *crea_nodo_o(){
    clienti_ord *node;
    node = (clienti_ord*)malloc(sizeof(clienti_ord));
    node->next = NULL;
    node->prev = NULL;
    node->rif = NULL;
    return node;
}

portata *crea_portata(){
    portata *node;
    node = (portata*)malloc(sizeof(portata));
    node->key = NULL;
    node->next = NULL;
    return node;
}

clienti *inserisci_n(clienti *last, clienti *node){
    last->next = node;
    node->prev = last;
    return node;
}
clienti_ord *inserisci_o(clienti_ord *head, clienti *node){
    clienti_ord *new_o = crea_nodo_o();
    clienti_ord *tmp = head;
    new_o->rif = node;
    node->rif = new_o;
    if ((head == NULL))
    {
        head = new_o;
        return head;
    }
    if (node->num < head->rif->num)
        {
            new_o->next = head;
            head->prev = new_o;
            head = new_o;
            return head;
        }
    

    while(tmp->next != NULL){
        if(node->num >= tmp->rif->num){
            tmp = tmp->next;
        }
        else{
            break;
        }
   
    }

    if((tmp->next == NULL) && (node->num >= tmp->rif->num))
    {
        tmp->next = new_o;
        new_o->prev = tmp;
    }
    else
    {
        new_o->next = tmp;
        new_o->prev = tmp->prev;
        tmp->prev->next = new_o;
        tmp->prev = new_o;
    }
    
   return head;    
}
char *stringa_opp(char *str, int l){
    char *neg;
    if (str[0] != '-')
    {
        neg = (char*)malloc((l + 2) * sizeof(char));
        neg[0] = '-';
        strcpy(neg + 1, str);
    }
    else {
        neg = (char*)malloc(l * sizeof(char));
        strcpy(neg, str + 1);
    }
    return neg;
}
int check_portata(portata *node, clienti *cliente){

    portata *tmp;
    char *neg;
    int l = strlen(node->key);
    int check = 0;

    if (cliente->pref == NULL)
    {
        return check;
    }

    tmp = cliente->pref;
    /*creazione stringa negata la stringa negata*/
    neg = stringa_opp(node->key, l);
    

    /*verifico la presenza delle clausole*/
    while (tmp != NULL)
    {
        if (strcmp(node->key, tmp->key) == 0)
        {
            check = 1;
        }
        if(strcmp(neg, tmp->key) == 0){
            free(neg);
            return check = 2;
        }
        tmp = tmp->next;
    }
    
    free(neg);
    return check;
}
void elimina_nodo(clienti *node){
    portata *port = node->pref, *aux_next;
    while (port != NULL)
    {
        aux_next= port->next;
        free(port->key);
        free(port);
        port = aux_next;
    }
}
gestisci_liste *inizializza(hashmap* map_all)
{
    gestisci_liste *liste;
    
    clienti *client_H, *new_n, *last;
    clienti_ord *client_ord_H;

    portata *new_port, *port_head;

    bool first = true;

    int rmv = 0;

    char delimiter[] = " ";
    char *richiesta;
    char *str;

    liste = (gestisci_liste*)malloc(sizeof(gestisci_liste));
    client_H = NULL;
    client_ord_H = NULL;
    last = NULL;
    
    
    
    //prendo una stringa per volta dal file
    while((str = leggi_din()) != NULL){
        if (first == false){
            
            
            new_n = crea_nodo_n();
            
            richiesta = strtok(str, delimiter);
            while (richiesta != NULL)
            {
                new_port = crea_portata();
                new_port->key = strdup(richiesta); 

                //check per vedere se presenti o meno e in caso rimuovere il nodo
                rmv = check_portata(new_port, new_n);
                if (rmv == 0)//tutto a posto
                {
                    port_head = new_n->pref;
                    new_n->pref = new_port;
                    new_n->num++;
                    new_port->next = port_head;
                }

                if (rmv == 1)//portata gia presente
                {   
                    free(new_port->key);
                    free(new_port);
                    new_port = NULL;
                }

                if (rmv == 2)//portata negata presente -> clausola sempre vera 
                {   
                    elimina_nodo(new_n);
                    free(new_n);
                    new_n = NULL;
                    break;
                }
                
               rmv = 0;     
               richiesta = strtok(NULL, delimiter);
            }
            if (client_H == NULL){

                client_H = new_n;
                last = client_H;
                client_ord_H = inserisci_o(client_ord_H, new_n);
                
            }
            else if (new_n != NULL)
            {
                last = inserisci_n(last, new_n);
                client_ord_H = inserisci_o(client_ord_H, new_n);
            }
            
        }


        else{
            
            first = false;
        }
        free(str);
    }
    liste->n_ord = client_H;
    liste->ord = client_ord_H;
    liste->last = last;
    
    return liste;
}

clienti *elimina_last(clienti *last, hashmap *map, int n, gestisci_liste *liste){
    clienti *aux;
    clienti_ord *cliente_o;
    cliente_o = last->rif;
    if (cliente_o->prev == NULL)
    {
        liste->ord = cliente_o->next;
    }
    else{
        cliente_o->prev->next = cliente_o->next;
        cliente_o->next->prev = cliente_o->prev;
    }
    

    aux = last->prev;
    aux->next = NULL;
    free(cliente_o);
    printf("-%d\n", n);
    //print_hashmap(map);
    //printf("\n\n");  
    elimina_nodo(last);
    return aux;
}



int main(int argc, char const *argv[])
{/*potrei tocliere clienti_H dalla struttura liste*/

    hashmap *hashmap_portate_acc, *hashmap_portate_all;
    gestisci_liste *liste;
    //clienti *client_H; 
    //clienti *last;
    clienti_ord *client_ord_H;
    //clienti_ord *aux_prev;

    //variabili di controllo
   /*portata *tmp;
    char* src;
    bool first = true;
    bool sod = false;
    bool found = false;
    unsigned int idx;
    int n = 0;
    //int num_cliente = 0;*/

    hashmap_portate_acc = create();
    hashmap_portate_all = create();
    printf("mappe create\n");
    /*inizializzazione delle liste*/

    liste = inizializza(hashmap_portate_all);
    

    if (liste == NULL)
        return 0;
    client_ord_H = liste->ord;
    //last = liste->last;
    print_lista_clienti_ord(client_ord_H);
    
    /*controlli ed inserimento in hash map
    while (client_ord_H != NULL)
    {
        tmp = client_ord_H->rif->pref;
        while ((tmp != NULL) && (sod != true))
        {
            src = strdup(tmp->key);
            src = stringa_opp(src, strlen(src));

           // printf("DEBUG: Sto passando alla hash function la chiave: '%s' (lunghezza: %zu)\n", src, strlen(src));
            
            idx = hash(src);

            printf("DEBUG: Risultato hash: %u\n", idx);
            printf("\n\n");
            if (hashmap_portate_acc->buckets[idx] != NULL)
            {
                found = search(hashmap_portate_acc, src);
            }
            if (found == true)
            {
                printf("%s\n", tmp->key);
                tmp = tmp->next;
                
            }
            else if (found == false)
            {
                if(!search(hashmap_portate_acc, tmp->key))
                    insert(hashmap_portate_acc, tmp->key);
                sod = true;
            }
            found = false;
            if ((tmp == NULL) && (sod == false))
            {   
                if (first == true)
                {
                    printf("KO\n");
                    first = false;
                }
                aux_prev = client_ord_H->prev;
                n++;
                last = elimina_last(last, hashmap_portate_acc, n, liste);
                client_ord_H = aux_prev->next;
                if (client_ord_H != NULL)
                {
                    tmp = client_ord_H->rif->pref;
                }
                else{
                    client_ord_H = liste->ord;
                }
                
                
                //print_lista_clienti_ord(liste->ord);
            }

 
        }
        
        //print_lista_clienti_ord(liste->ord);
        if (client_ord_H != NULL)
        {
            client_ord_H = client_ord_H->next;
            sod = false;
        }
        
        
    }
    //liste->last = last;*/
    printf("OK\n");

    //print_gestisci_liste(liste);
    /*elimina heap*/    
    
    free_map(hashmap_portate_acc);
    free(liste);

    return 0;
}