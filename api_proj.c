#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>

#define hashmap_max 1000

int tot_var;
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
    stato_cliente stato_in;
    int conta_un;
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
typedef struct occur{
    clienti *cliente;
    assegnamento a;
    struct occur *next;
}occur;
typedef struct unit_node {
    clienti *rif;
    struct unit_node *next;
} unit_node;
typedef struct gestisci_unit{
    unit_node *head;
    unit_node *last;
}gestisci_unit;
/********************************dichiarazione funzioni********************************/
//ripulisci struct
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
void elimina_occ(occur **occ){
    for (int i = 0; i < tot_var; i++)
    {
        while (occ[i] != NULL)
        {
            occur *app = occ[i]->next;
            free(occ[i]);
            occ[i] = app;
        }
    }
     
}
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
//funzione per cercare nella mappa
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
    node->stato_in = NON_DECISA;
    node->conta_un = 0;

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
            vect[id].key = NULL;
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
                        new->stato_in = VERA;
                    }
                    new->conta_un++;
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
            tot_var = map_all->tot;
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
int get_dim(portata *head){
    int dimensione = 0;
    while (head != NULL)
    {
        dimensione++;
        head = head->next;
    }
    return dimensione;
}
void clean_occ(occur **occ, clienti *to_remove){
    portata *app = to_remove->pref;
    occur *prev, *curr;
    while (app != NULL)
    {
        curr = occ[app->id];
        prev = NULL;
        while (curr != NULL) {
            if (curr->cliente == to_remove) {
                if (prev == NULL) {
                    occ[app->id] = curr->next;
                } else {
                    prev->next = curr->next;
                }
                free(curr);
                break;
            }
            prev = curr;
            curr = curr->next;
        }
        app = app->next;
    }
}
portata *aggiungi_in_pila(portata *v,portata *head, portata *to_insert){
    v[to_insert->id].a = to_insert->a;
    if (to_insert == NULL)
        return head;
    to_insert->next = head;
    return to_insert;
}
portata *rimuovi_da_pila(portata *v, int checkpoint, portata *head, occur **occ){
    int dim = get_dim(head);
    occur *app=NULL;
    while (dim > checkpoint && head != NULL)
    {
        app = occ[head->id];
        while (app != NULL)
        {
            if (app->a != v[head->id].a)
            {
                app->cliente->conta_un++;
            }
            app = app->next;
        }
        v[head->id].a = UNASSIGNED;
        portata *new_head;
        if (head == NULL)
            return NULL;
        new_head = head->next;
        free(head->key);
        free(head);
        head = new_head;
        dim--;
    }
    return head;
}
unit_node *unit_contr(portata *v, occur **occ, gestisci_unit * list, portata *to_add){
    int id = to_add->id;
    occur *app = occ[id];    
    unit_node *tail = list->last;
    while (app != NULL)
    {
        if (app->a != v[id].a) {
            app->cliente->conta_un--;
            if (app->cliente->conta_un == 1) {
                unit_node *new = (unit_node*)malloc(sizeof(unit_node));
                new->rif = app->cliente;
                if (tail == NULL)
                {
                    tail = new;
                    list->head = new;
                    new->next = NULL;
                }
                else
                {
                    tail->next = new;
                    new->next = NULL;
                    tail = new;
                }
            }
        }
        app = app->next;
    }
    return tail;
}
void ripristina_unit(gestisci_unit *lista) {
    unit_node *curr = lista->head;
    while (curr != NULL) {
        unit_node *tmp = curr->next;
        free(curr);
        curr = tmp;
    }
    lista->head = NULL;
    lista->last = NULL;
}
stato_cliente valuta_cliente(portata *v, clienti *node){
    portata *tmp = node->pref;
    stato_cliente state = FALSA; 
    while (tmp != NULL)
    {
        
        if (v[tmp->id].a == tmp->a)
        {
            return VERA;
        }
        if (v[tmp->id].a == UNASSIGNED)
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
stato valuta_all(clienti *head, portata *v){
    stato_cliente stato_client;
    bool tutto_sod =true;
    while (head != NULL)
    {
        if (head->stato_in != VERA)
        {
            stato_client = valuta_cliente(v, head);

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
int conta_unassigned(portata *v, clienti *cliente){
    int un = 0;
    portata* portate = cliente->pref;
    while (portate != NULL)
    {
        if (v[portate->id].a == UNASSIGNED)
        {
            un++;
        }
        portate = portate->next;
    }
    return un;
}
portata *prendi_prima_unassigned(portata *v){
    for (int i = 0; i < tot_var; i++)
    {
        if (v[i].a == UNASSIGNED)
        {
            portata *result;
            result = crea_portata();
            result->a = TRUE;
            result->id = i;
            return result;
        }  
    }
    return NULL;
}
portata * scegli_clausola(clienti *head, portata *vect, contatori *counters){
    /*implemento una specie di versione del MOMs*/
    int k =-1, num_un = 0;
    stato_cliente statoC;
    clienti *tmp = head;
    portata *aux = NULL, *result = NULL;
    int neg, pos, miglior_id = -1;
    double score, best = -1.0;
    while (tmp != NULL)
    {   
        num_un = 0;
        if (tmp->stato_in != VERA)
        {
            statoC = valuta_cliente(vect, tmp);
            if (statoC != VERA)
            {
                num_un = tmp->conta_un;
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
        return prendi_prima_unassigned(vect); 
    }
    
    for (int i = 0; i < tot_var; i++)
    {
        counters[i].neg = 0;
        counters[i].pos = 0;
    }
    if (counters == NULL)
    {
        return prendi_prima_unassigned(vect);
    }
    tmp = head;
    while (tmp != NULL)
    {
        if (tmp->stato_in != VERA)
        {
            statoC = valuta_cliente(vect, tmp);

            if ((statoC != VERA) && (tmp->conta_un == k))
            {
                aux = tmp->pref;
                while (aux != NULL)
                {
                    if (vect[aux->id].a == UNASSIGNED)
                    {
                        if (aux->id >= 0 && aux->id < tot_var)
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
    for (int i = 0; i < tot_var; i++)
    {
        neg = counters[i].neg;
        pos = counters[i].pos;

        if ((neg + pos)  == 0)
            continue;

        //formula per definire lo score del MOMs
       
        score = (neg + pos) * (1<<k) + (pos * neg);
        if (score > best)
        {
            best = score;
            miglior_id = i;
        }
    }
    if (miglior_id < 0 || miglior_id > tot_var)
    {
        
        return prendi_prima_unassigned(vect);
    }
    result = crea_portata();
    result->id = miglior_id;
    if (counters[miglior_id].neg <= counters[miglior_id].pos)
    {
        result->a = TRUE;
    }
    else{
        result->a = FALSE;
    }
    return result;
}
gestisci_ricorsioni *dpll_ricorsiva(clienti *head, portata *vect, gestisci_ricorsioni *stato_parz, contatori *counters, occur **occ, gestisci_unit *pila_unit){
    stato s;
    portata *pila = stato_parz->head_pila;
    unit_node *scorri = NULL;
    unit_node *unit = pila_unit->head, *tail = pila_unit->last;
    portata *scelta_var_check = NULL, *app = NULL;
    assegnamento a;
    int app_id;
    int dim_corr = get_dim(pila);
    int dopo_prop;
    while(unit != NULL){
        app = unit->rif->pref;
        while (app != NULL)
        {   
            if (vect[app->id].a == app->a)
            {
                break;
            }
            if (vect[app->id].a == UNASSIGNED)
            {
                vect[app->id].a = app->a;
                portata *result = crea_portata();
                result->id = app->id;
                result->a = app->a;
                pila = aggiungi_in_pila(vect, pila, result);
                tail = unit_contr(vect, occ, pila_unit, result);
                pila_unit->last = tail;
                break;
            }
            app = app->next;
        }
        if (app == NULL)
        {
            pila = rimuovi_da_pila(vect, dim_corr, pila, occ);      
            ripristina_unit(pila_unit);
            stato_parz->sat = false;
            stato_parz->head_pila = pila;
            return stato_parz;
        }
        
        scorri = unit->next;
        free(unit);
        pila_unit->head = scorri;
        if (scorri == NULL) {
            pila_unit->last = NULL;
        }
        unit = scorri;   
    }

    s = valuta_all(head, vect);

    if (s == CONFLITTO)
    {
        pila = rimuovi_da_pila(vect, dim_corr, pila, occ);
        ripristina_unit(pila_unit);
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
    scelta_var_check = scegli_clausola(head, vect, counters);
    if (scelta_var_check == NULL)
    {
        pila = rimuovi_da_pila(vect, dim_corr, pila, occ);
        ripristina_unit(pila_unit);
        stato_parz->sat = false;
        stato_parz->head_pila = pila;
        return stato_parz;
    }
    
    //roba di appoggio
    app_id = scelta_var_check->id;
    a = scelta_var_check->a;

    stato_parz->head_pila = aggiungi_in_pila(vect, pila, scelta_var_check);
    tail = unit_contr(vect, occ, pila_unit, scelta_var_check);
    pila_unit->last = tail;
    stato_parz = dpll_ricorsiva(head, vect, stato_parz, counters, occ, pila_unit); 

    pila = stato_parz->head_pila;
    if (stato_parz->sat == true)
    {
        return stato_parz;
    }
    
    pila = rimuovi_da_pila(vect, dopo_prop, pila, occ);
    ripristina_unit(pila_unit);
    scelta_var_check = NULL;

    if (a == FALSE)
    {
       scelta_var_check = crea_portata();
       scelta_var_check->id = app_id;
       scelta_var_check->a = TRUE;
       pila = aggiungi_in_pila(vect, pila, scelta_var_check);
       tail = unit_contr(vect, occ, pila_unit, scelta_var_check);
    }
    
    else if (a == TRUE)
    {
       scelta_var_check = crea_portata();
       scelta_var_check->id = app_id;
       scelta_var_check->a = FALSE;
       pila = aggiungi_in_pila(vect, pila, scelta_var_check);
       tail = unit_contr(vect, occ, pila_unit, scelta_var_check);
    }

    stato_parz->head_pila = pila;
    pila_unit->last = tail;
    stato_parz = dpll_ricorsiva(head, vect, stato_parz, counters, occ, pila_unit);

    if (stato_parz->sat == true)
    {   
        return stato_parz;
    }

    stato_parz->head_pila = rimuovi_da_pila(vect, dim_corr, stato_parz->head_pila, occ);
    ripristina_unit(pila_unit);
    stato_parz->sat = false;
    return stato_parz;

}
void dpll(portata *vect, gestisci_lista *liste){

    clienti *head = liste->head_clienti; 
    gestisci_ricorsioni *stato_fin = (gestisci_ricorsioni*)malloc(sizeof(gestisci_ricorsioni));
    gestisci_unit *lista_pila = (gestisci_unit*)malloc(sizeof(gestisci_unit));
    stato_fin->head_pila = NULL;
    stato_fin->sat =false;
    bool first = true;
    int cont = 1;
    contatori *counters = (contatori*)calloc(tot_var, sizeof(contatori));
    
    occur **occ = (occur**)calloc(tot_var, sizeof(occur*));

    clienti *curr_c = liste->head_clienti;
    while (curr_c != NULL) {
        portata *curr_p = curr_c->pref;
        int cont = 0;

        while (curr_p != NULL) {
            
            occur *nuovo_occ = (occur*)malloc(sizeof(occur));
            nuovo_occ->cliente = curr_c;
            nuovo_occ->a = curr_p->a; 
            nuovo_occ->next = occ[curr_p->id];
            occ[curr_p->id] = nuovo_occ;
            cont++;
            curr_p = curr_p->next;
        }
        curr_c->conta_un = cont;
        curr_c = curr_c->next;
        }
    lista_pila->head = NULL;
    lista_pila->last = NULL;

    //posso vedere di fare una scnasione iniziale pe le unitarie
    do
    {
        stato_fin = dpll_ricorsiva(head, vect, stato_fin, counters, occ, lista_pila);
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
                clean_occ(occ, to_remove);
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
    elimina_occ(occ);
    free(occ);
    free(lista_pila);
    free(counters);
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

    dpll(vect, liste);
    printf("OK\n");
    /*elimina heap*/
    free_struct(liste->head_clienti);
    free(vect);
    free(liste);
    fflush(stdout);
    return 0;
}