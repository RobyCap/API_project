#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>

#define hashmap_max 100

/*
 * da fare:
 * devo inizializzare tutto il vettore sfruttando la mappa (crea inizializza vettore)
 * elimino la mappa
 * uso nelle ricorsioni e nelle ricerche solo degli id
 * parto da inizializza
 * 
 * 
 *
 * 
 */
typedef enum assegnamento { TRUE, UNASSIGNED, FALSE } assegnamento;
typedef enum stato {CONFLITTO, NON_RISOLTA, SODDISFATTA} stato;
typedef enum stato_cliente{FALSA, NON_DECISA, VERA} stato_cliente;
/*hash map portate*/
typedef struct portata{
    char *key;
    struct portata *next;
    assegnamento a;
    int id;
} portata;
typedef struct hashmap{
    portata **buckets;
    int tot;
}hashmap;
/*lista clienti*/
typedef struct clienti{
    portata *pref;
    struct clienti *prev;
    struct clienti *next;
    stato_cliente stato_c;
}clienti;
typedef struct gestisci_lista{
    clienti *head_clienti;
    clienti *last;
    portata *v;
}gestisci_lista;
typedef struct gestisci_ricorsioni{
    bool sat;
    portata *head_pila;
}gestisci_ricorsioni;
typedef struct contatori{
    int pos;
    int neg;
}contatori;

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
    map->tot = 0;
    return map;
    
}

//funzioni per inserire nella mappa
void insert(hashmap *map, char *key, int last_id){
    unsigned int idx;
    portata *new_portata, *curr;
    new_portata = (portata*)malloc(sizeof(portata));
    new_portata->key = strdup(key);
    new_portata->a = UNASSIGNED;
    new_portata->id = last_id;

    idx = hash(key);
    curr = map->buckets[idx];
    new_portata->next = curr;
    map->buckets[idx] = new_portata;

    return;
}
void insert_mod(hashmap *map, char *key, assegnamento a){
    unsigned int idx = hash(key);

    portata *curr = map->buckets[idx];

    while (curr != NULL){
        if(strcmp(curr->key, key) == 0){
            curr->a = a;
            return;
        }
        curr = curr->next;
    }
    return;
}

//funzione per cercare nella mappa
assegnamento search(hashmap *map, char *key, assegnamento state){

    unsigned int idx = hash(key);
    portata *curr = map->buckets[idx];

    while (curr != NULL){
        if(strcmp(curr->key, key) == 0){
            if (curr->a == state)
            {
                return TRUE;
            }
        
            else if (curr->a == UNASSIGNED)
            {
                return UNASSIGNED;
            }
            else{
                return FALSE;
            }
            
        }
        curr = curr->next;
    }
    return FALSE;
}
int get_id(hashmap *map, char *key){
    unsigned int idx = hash(key);
    portata *curr = map->buckets[idx];

    while (curr != NULL){
        if(strcmp(curr->key, key) == 0){
            return curr->id;
        }
        curr = curr->next;
    }
    return -1;
}
portata *search_id(hashmap *map_all, int id){
    portata *curr = NULL;
    for (int i = 0; i < hashmap_max; i++)
    {
        curr = map_all->buckets[i];
        while (curr != NULL){
            if(curr->id == id){
                return curr;
            }
            curr = curr->next;
        }
    }
    return curr;
}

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
        if (lung == 0)
        {
            free(buff);
            return NULL;
        }
    }
    buff[lung] = '\0';
    char *buff_esatto = realloc(buff, lung + 1);

    return buff_esatto ? buff_esatto : buff;
}
clienti *crea_nodo(){
    clienti *node;
    node = (clienti*)malloc(sizeof(clienti));
    node->next = NULL;
    node->pref = NULL;
    node->prev = NULL;
    node->stato_c = NON_DECISA;

    return node;
}
portata *crea_portata(){
    portata *node;
    node = (portata*)malloc(sizeof(portata));
    node->key = NULL;
    node->next = NULL;
    node->a = UNASSIGNED;
    node->id = -1;
    return node;
}
clienti *inserisci_n(clienti *last, clienti *node){
    last->next = node;
    node->prev = last;
    return node;
}
int check_portata(portata *node, clienti *cliente){

    portata *tmp;
    int check = 0;
    if (cliente->pref == NULL)
    {
        return check;
    }
    tmp = cliente->pref;
    while (tmp != NULL)
    {
        if (node->id == tmp->id)
        {
            if(node->a == tmp->a)
                check = 1; 
            else
                return 2;
        }
        tmp = tmp->next;
    }
    return check;
}
void elimina_port(portata *node){
    free(node->key);
    free(node);
    return;
}
void elimina_pila(portata *head){
    while (head != NULL)
    {
        portata *app = head->next;
        free(head);
        head = app;
    }
    return;
}
void elimina_nodo(clienti *node){
    portata *port = node->pref, *aux_next;
    while (port != NULL)
    {
        aux_next= port->next;
        free(port);
        port = aux_next;
    }
    free(node);
    return;
}
void free_struct(clienti *head){
    while (head != NULL)
    {
        clienti * app = head->next;
        elimina_nodo(head);
        head = app;
    }
    
}
portata *inizializza_vect(hashmap *map){

    portata *vect, *tmp = NULL;
    int id;
    vect = (portata*)calloc(map->tot, sizeof(portata));

    for (int i = 0; i < hashmap_max; i++)
    {
        tmp = map->buckets[i];
        while (tmp != NULL)
        {   
            id = tmp->id;
            vect[id].a = UNASSIGNED;
            vect[id].key = strdup(tmp->key);
            vect[id].next = NULL;
            vect[id].id = -1;       
            tmp = tmp->next;     
        }
    }
    return vect;
}
gestisci_lista *inizializza(hashmap *map_all)
{
    gestisci_lista *liste; 
    clienti *client_H, *new, *last;
    portata *new_port, *port_head;
    bool first = true;
    int rmv = 0;
    int last_id = 0;
    char delimiter[] = " ";
    char *richiesta = NULL;
    char *str;
    
    liste = (gestisci_lista*)malloc(sizeof(gestisci_lista));
    client_H = NULL;
    last = NULL;
    map_all->tot = 1;
    
    while((str = leggi_din()) != NULL){
        if (first == false){
            
            new = crea_nodo();
            richiesta = strtok(str, delimiter);
            while (richiesta != NULL)
            {
                new_port = crea_portata();

                if (richiesta[0] == '-')
                {
                    new_port->key = NULL;
                    new_port->id = get_id(map_all, richiesta + 1);
                    new_port->a = FALSE;
                }
                else{
                    new_port->key = NULL;
                    new_port->id = get_id(map_all, richiesta); 
                    new_port->a = TRUE;
                    
                }
                
                rmv = check_portata(new_port, new);
                if (rmv == 0 || rmv == 2)//tutto a posto
                {
                    port_head = new->pref;
                    new->pref = new_port;
                    new_port->next = port_head;
                    if (rmv == 2)
                    {
                        new->stato_c = VERA;
                    }
                    
                }

                if (rmv == 1)//portata gia presente
                {   
                    free(new_port);
                    new_port = NULL;
                }                
               rmv = 0;
               richiesta = strtok(NULL, delimiter);
            }
            
            if (new != NULL) {
                if (new->pref == NULL) {
                    elimina_nodo(new);
                } else {
                    if (client_H == NULL) {
                        client_H = new;
                        last = client_H;
                    } else {
                        last = inserisci_n(last, new);
                    }
                }
            }
            free(str);
        }

        else{
            richiesta = strtok(str, delimiter);
            while (richiesta != NULL)
            {

                insert(map_all, richiesta, last_id);
                richiesta = strtok(NULL, delimiter);
                last_id++;
                map_all->tot++;
            }
            liste->v = inizializza_vect(map_all);
            first = false;
            free(str);
        }
    }
    liste->head_clienti = client_H;
    liste->last = last;
    free_map(map_all);
    return liste;
}
/*gestione pila accettati*/
portata *push(portata *to_insert, portata *head){
    if (to_insert == NULL)
        return head;
    to_insert->next = head;
    return to_insert;
}
portata *pop(portata *head){
    portata *new_head;
    if (head == NULL)
        return NULL;
    new_head = head->next;
    free(head->key);
    free(head);
    return new_head;
}
int get_dim(portata *head){
    int dimensione = 0;
    while (head != NULL)
    {
        dimensione++;
        head = head->next;
    }
    return dimensione;
}
/*gestione dell'inetro dpll*/
portata *aggiungi_in_pila(hashmap *map_all,portata *head, portata *to_insert){
    insert_mod(map_all, to_insert->key, to_insert->a);    
    return push(to_insert, head);
}
portata *rimuovi_da_pila(hashmap *map_all, int checkpoint, portata *head){
    int dim = get_dim(head);
    
    while (dim > checkpoint && head != NULL)
    {
        insert_mod(map_all, head->key, UNASSIGNED);
        head = pop(head);
        dim--;
    }
    return head;
}
portata *estrai_unit(clienti *head, hashmap *map_all){
    portata *tmp, *single = NULL;
    assegnamento sod = FALSE;
    int not_assigned = 0;

    while (head != NULL)
    {
        tmp = head->pref;
        not_assigned = 0;
        single = NULL;
        while (tmp != NULL)
        {
            
            sod = search(map_all, tmp->key, tmp->a);
            if (sod == FALSE)
            {
                tmp = tmp->next;
            }
            else if (sod == TRUE)
            {
                break;
            }
            else{
                not_assigned += 1;
                single = tmp;
                tmp = tmp->next;
            }
        }
        if ((not_assigned == 1) && (sod != TRUE))
        {
            return single;
        }
        
        head = head->next;
    }
    
    return NULL;
}
stato_cliente valuta_cliente(hashmap *map_all, clienti *node){
    portata *tmp = node->pref;
    stato_cliente state = FALSA;
    assegnamento a;
    while (tmp != NULL)
    {
        a = search(map_all, tmp->key, tmp->a);
        if (a == TRUE)
        {
            return VERA;
        }
        if (a == UNASSIGNED)
        {
            state = NON_DECISA;
        }
       tmp = tmp->next;
    }

    if (state == NON_DECISA)
    {
        return state;
    }
    
    return state;

}
stato valuta_all(clienti *head, hashmap *map_all){
    stato_cliente stato_client;
    bool tutto_sod =true;
    while (head != NULL)
    {
        if (head->stato_c != VERA)
        {
            stato_client = valuta_cliente(map_all, head);

            if (stato_client == NON_DECISA)
            {
                tutto_sod = false;
            }
            if (stato_client == FALSA)
            {
                return CONFLITTO;
            }
        }
        head = head->next;
        
    }
    if (tutto_sod == true)
    {
        return SODDISFATTA;
    }
    else{
        return NON_RISOLTA;
    }
}
int conta_unassigned(hashmap *map_all, clienti *cliente){
    int un = 0;
    portata* portate = cliente->pref;
    while (portate != NULL)
    {
        if (search(map_all, portate->key, portate->a) == UNASSIGNED)
        {
            un++;
        }
        portate = portate->next;
    }
    return un;
}
portata *prendi_prima_unassigned(hashmap *map_all){
    portata *curr;
    for (unsigned int bucket = 0; bucket < hashmap_max; bucket++){
        curr = map_all->buckets[bucket];
        if (curr == NULL){
            continue;
        }
        while (curr){
            if (curr->a == UNASSIGNED)
            {
                portata *result = crea_portata();
                result->key = strdup(curr->key);
                result->a = TRUE;
                return result;
            }
            curr = curr->next;
        }
    }
    return NULL;
}
portata * scegli_clausola(clienti *head, hashmap *map_all){
    /*implemento una specie di versione del MOMs*/
    int k =-1, num_un = 0;
    stato_cliente statoC;
    clienti *tmp = head;
    portata *miglior_var = NULL, *aux = NULL, *result = NULL;
    int tot = map_all->tot;
    int neg, pos, miglior_id = -1;
    double score, best = -1.0;
    double weight;
    contatori *counters = NULL;

    while (tmp != NULL)
    {   
        num_un = 0;
        if (tmp->stato_c != VERA)
        {
            statoC = valuta_cliente(map_all, tmp);
            if (statoC != VERA)
            {
                num_un = conta_unassigned(map_all, tmp);
            }
            if (num_un > 0)
            {
                if (k > 0 && num_un < k)
                {
                    k = num_un;
                }
                else if (k < 0)
                {
                    k = num_un;
                }
            }
        }
        tmp = tmp->next;
    }
    if (k == -1)
    {
        return prendi_prima_unassigned(map_all); 
    }
    
    counters = (contatori*)calloc(tot, sizeof(contatori));
    
    if (counters == NULL)
    {
        return prendi_prima_unassigned(map_all);
    }

    tmp = head;

    while (tmp != NULL)
    {
        if (tmp->stato_c != VERA)
        {
            statoC = valuta_cliente(map_all, tmp);

            if ((statoC != VERA) && (conta_unassigned(map_all, tmp) == k))
            {
                aux = tmp->pref;
                while (aux != NULL)
                {
                    if (search(map_all, aux->key, UNASSIGNED) == TRUE)
                    {
                        if (aux->id >= 0 && aux->id < tot)
                        {
                            if (aux->a == TRUE)
                            {
                                counters[aux->id].pos++; 
                            }
                            
                            else{
                                counters[aux->id].neg++; 
                            } 
                        }
                    }
                    aux = aux->next;
                }  
            }
        }
        tmp = tmp->next; 
    }

    for (int i = 0; i < tot; i++)
    {
        neg = counters[i].neg;
        pos = counters[i].pos;

        if ((neg + pos)  == 0)
            continue;
        //formula per definire lo score del MOMs
        weight = (k > 20) ? 1 << 20 : 1 << k;
        score = (neg + pos) * weight + (pos * neg);
        if (score > best)
        {
            best = score;
            miglior_id = i;
        }
    }
    miglior_var = search_id(map_all, miglior_id);
    if (miglior_var == NULL)
    {
        free(counters);
        return prendi_prima_unassigned(map_all);
    }
    
    result = crea_portata();

    result->key = strdup(miglior_var->key);
    
    if (counters[miglior_id].neg <= counters[miglior_id].pos)
    {
        result->a = TRUE;
    }
    else{
        result->a = FALSE;
    }
    free(counters);
    return result;
}
gestisci_ricorsioni *dpll_ricorsiva(clienti *head, hashmap *map_all, gestisci_ricorsioni *stato_parz){
    //CONTINUA DA QUIIIII
    stato s;
    portata *pila = stato_parz->head_pila;
    portata *unit = NULL;
    portata *scelta_var_check = NULL;
    assegnamento sod;
    assegnamento a;
    char *app_key;
    int dim_corr = get_dim(pila);
    int dopo_prop;
    
    while ((unit = estrai_unit(head, map_all)) != NULL)
    {
        sod = search(map_all, unit->key, unit->a);
        if (sod == FALSE)
        {
            pila = rimuovi_da_pila(map_all, dim_corr, pila);
            stato_parz->sat = false;
            stato_parz->head_pila = pila;
            return stato_parz;
        }
        if (sod == UNASSIGNED)
        {
            insert_mod(map_all, unit->key, unit->a);
            portata *result = crea_portata();
            result->key = strdup(unit->key);
            result->a = unit->a;
            pila = aggiungi_in_pila(map_all, pila, result);
            
        }

        else{
            break;
        }

    }
    s = valuta_all(head, map_all);

    if (s == CONFLITTO)
    {
        pila = rimuovi_da_pila(map_all, dim_corr, pila);
        stato_parz->sat = false;
        stato_parz->head_pila = pila;
        return stato_parz;
    }
    if (s == SODDISFATTA)
    {
        stato_parz->sat = true;
        stato_parz->head_pila = pila;
        return stato_parz;
    }

    dopo_prop = get_dim(pila);

    scelta_var_check = scegli_clausola(head, map_all);

    if (scelta_var_check == NULL)
    {
        pila = rimuovi_da_pila(map_all, dim_corr, pila);
        stato_parz->sat = false;
        stato_parz->head_pila = pila;
        return stato_parz;
    }
    
    //roba di appoggio
    app_key = strdup(scelta_var_check->key);
    a = scelta_var_check->a;

    stato_parz->head_pila = aggiungi_in_pila(map_all, pila, scelta_var_check);
    stato_parz = dpll_ricorsiva(head, map_all, stato_parz); 

    pila = stato_parz->head_pila;
    if (stato_parz->sat == true)
    {
        free(app_key);
        return stato_parz;
    }
    
    pila = rimuovi_da_pila(map_all, dopo_prop, pila);
    scelta_var_check = NULL;


    if (a == FALSE)
    {
       scelta_var_check = crea_portata();
       scelta_var_check->key = strdup(app_key);
       scelta_var_check->a = TRUE;
       pila = aggiungi_in_pila(map_all, pila, scelta_var_check);
    }
    
    else if (a == TRUE)
    {
       scelta_var_check = crea_portata();
       scelta_var_check->key = strdup(app_key);
       scelta_var_check->a = FALSE;
       pila = aggiungi_in_pila(map_all, pila, scelta_var_check);
    }

    stato_parz->head_pila = pila;
    stato_parz = dpll_ricorsiva(head, map_all, stato_parz);

    if (stato_parz->sat == true)
    {   
        free(app_key);
        return stato_parz;
    }

    stato_parz->head_pila = rimuovi_da_pila(map_all, dim_corr, stato_parz->head_pila);
    stato_parz->sat = false;

    free(app_key);

    return stato_parz;

}
void dpll(hashmap *map_all, gestisci_lista *liste){

    clienti *head = liste->head_clienti; 
    gestisci_ricorsioni *stato_fin = (gestisci_ricorsioni*)malloc(sizeof(gestisci_ricorsioni));
    stato_fin->head_pila = NULL;
    stato_fin->sat =false;
    bool first = true;
    int cont = 1;
    do
    {
        stato_fin = dpll_ricorsiva(head, map_all, stato_fin);
        elimina_pila(stato_fin->head_pila);
        stato_fin->head_pila = NULL;
        if (stato_fin->sat == true)
        {
           break;
        }
        else{
            clienti *to_remove = liste->last;
            if (to_remove != NULL)
            {
                liste->last = to_remove->prev;
                if (liste->last != NULL)
                {
                    liste->last->next =NULL;
                }
                else{
                    liste->head_clienti = NULL;
                }
                elimina_nodo(to_remove);
            }
        }
        if (first == true)
        {
            printf("KO\n");
            first = false;
        }
        
        printf("-%d\n", cont);
        cont++;

    } while (stato_fin->sat == false);
    free(stato_fin);
    return;
    
}
int main(int argc, char const *argv[])
{
    hashmap *hashmap_portate_all;
    portata *vect;
    gestisci_lista *liste;
    hashmap_portate_all = create();
    /*inizializzazione delle liste*/

    liste = inizializza(hashmap_portate_all);
    vect = liste->v;

    if (liste == NULL)
        return 0;

    dpll(hashmap_portate_all, liste);
    printf("OK\n");

    /*elimina heap*/


    free_map(hashmap_portate_all);//da mettere sotto vect
    free_struct(liste->head_clienti);
    free(liste);

    //evo ripulire vect
    fflush(stdout);

    return 0;
}