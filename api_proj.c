#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>

//this program is an optimized dppl algorithm that continues to search for satisfiabilty util it finds it, it works with POS
//formulae

//depends on how many possible variable you decide to have
#define HASH_MAP_SIZE 1000

int total_variables;


/**************enumeration for identification of the possible states****************/
typedef enum assignment { TRUE, UNASSIGNED, FALSE } assignment;
typedef enum var_state {CONFLICT, NOT_RESOLVED, SATISFIED} var_state;
typedef enum clause_state{NEGATIVE, NOT_DECIDED, POSITIVE} clause_state;

/**************struct for managing the formula****************/
typedef struct variable{
    char *key;
    struct variable *next;
    assignment a;
    int id;
} variable;

typedef struct hashmap{
    variable **buckets;
    int tot;
}hashmap;


typedef struct clause{
    variable *variables;
    struct clause *prev;
    struct clause *next;
    clause_state variable_state_initial;
    int unassigned_count;
}clause;

typedef struct formula{
    clause *first_clause;
    clause *last;
    variable *v;
}formula;

/**************Structures supporting solver optimizations****************/

typedef struct solver_state{
    bool sat;
    variable *stack_head;
}solver_state;

typedef struct polarity_counts{
    int pos;
    int neg;
}polarity_counts;

typedef struct occurrence{
    clause *containing_clause;
    assignment a;
    struct occurrence *next;
}occurrence;

typedef struct unit_node {
    clause *clause;
    struct unit_node *next;
} unit_node;

typedef struct unit_queue{
    unit_node *head;
    unit_node *last;
}unit_queue;


/**************functions declaration****************/

// Release allocated structures in order to avoid memory leak
void free_variable(variable *node){
    free(node->key);
    free(node);
    return;
}
void free_stack(variable *head){
    while (head != NULL)
    {
        variable *app = head->next;
        free(head);
        head = app;
    }
    return;
}
void free_clause(clause *node){
    variable *current_variable = node->variables, *next_variable;
    while (current_variable != NULL)
    {
        next_variable = current_variable->next;
        free(current_variable);
        current_variable = next_variable;
    }
    free(node);
    return;
}
void free_clauses(clause *head){
    while (head != NULL)
    {
        clause * app = head->next;
        free_clause(head);
        head = app;
    }

}
void free_map(hashmap *map){
    if (map == NULL) return;
    variable *curr = NULL, *tmp = NULL;
    for (int i = 0; i < HASH_MAP_SIZE; i++)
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
void free_occurrences(occurrence **occ){
    for (int i = 0; i < total_variables; i++)
    {
        while (occ[i] != NULL)
        {
            occurrence *app = occ[i]->next;
            free(occ[i]);
            occ[i] = app;
        }
    }

}

// Hash map operations
unsigned long hash_string(char *str) {

        unsigned long hash_string = 5381;
        int c;
        // djb2 hash function used
        while ((c = *str++))
            hash_string = ((hash_string << 5) + hash_string) + c;
        return hash_string % HASH_MAP_SIZE;

}

hashmap *create(){

    hashmap *map = (hashmap*)malloc(sizeof(hashmap));
    map->buckets = (variable**)calloc(HASH_MAP_SIZE, sizeof(variable*));
    map->tot = 0;
    return map;

}

void insert(hashmap *map, char *key, int last_id){
    unsigned int idx;
    variable *new_variable, *curr;
    new_variable = (variable*)malloc(sizeof(variable));
    new_variable->key = strdup(key);
    new_variable->a = UNASSIGNED;
    new_variable->id = last_id;

    idx = hash_string(key);
    curr = map->buckets[idx];
    new_variable->next = curr;
    map->buckets[idx] = new_variable;

    return;
}

int get_variable_id(hashmap *map, char *key){
    unsigned int idx = hash_string(key);
    variable *curr = map->buckets[idx];

    while (curr != NULL){
        if(strcmp(curr->key, key) == 0){
            return curr->id;
        }
        curr = curr->next;
    }
    return -1;
}

// Formula and clause operations
clause *create_clause(){
    clause *node;
    node = (clause*)malloc(sizeof(clause));
    node->next = NULL;
    node->variables = NULL;
    node->prev = NULL;
    node->variable_state_initial = NOT_DECIDED;
    node->unassigned_count = 0;

    return node;
}
variable *create_variable(){
    variable *node;
    node = (variable*)malloc(sizeof(variable));
    node->key = NULL;
    node->next = NULL;
    node->a = UNASSIGNED;
    node->id = -1;
    return node;
}
clause *append_clause(clause *last, clause *node){
    last->next = node;
    node->prev = last;
    return node;
}
int check_variable(variable *node, clause *node_clause){

    variable *tmp;
    int check = 0;
    if (node_clause->variables == NULL)
    {
        return check;
    }
    tmp = node_clause->variables;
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
variable *initialize_variables(hashmap *map){

    variable *vect, *tmp = NULL;
    int id;
    vect = (variable*)calloc(map->tot, sizeof(variable));

    for (int i = 0; i < HASH_MAP_SIZE; i++)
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

// Portable replacement for the POSIX getline() function.
long portable_getline(char **lineptr, size_t *n, FILE *stream) {
    if (lineptr == NULL || n == NULL || stream == NULL) {
        return -1;
    }

    if (*lineptr == NULL || *n == 0) {
        *n = 256;
        *lineptr = (char *)malloc(*n);
        if (*lineptr == NULL) {
            return -1;
        }
    }

    size_t pos = 0;
    int c;
    while ((c = fgetc(stream)) != EOF) {
        if (pos + 1 >= *n) {
            size_t new_size = *n * 2;
            char *new_ptr = (char *)realloc(*lineptr, new_size);
            if (new_ptr == NULL) {
                return -1;
            }
            *lineptr = new_ptr;
            *n = new_size;
        }
        (*lineptr)[pos++] = (char)c;
        if (c == '\n') {
            break;
        }
    }

    if (pos == 0 && c == EOF) {
        return -1;
    }

    (*lineptr)[pos] = '\0';
    return (long)pos;
}

//it extracts form the stdin file all the different variables and puts them inside the map in order to know their exact number
//and create with precision the next structures
formula *initialize_formula(hashmap *map_all)
{
    formula *current_formula;
    clause *first_clause, *new, *last;
    variable *new_variable, *variable_head;
    bool first = true;
    size_t char_in = 0;
    long tot_char;
    int check_result = 0;
    int last_id = 0;
    char delimiter[] = " \r\n";
    char *token = NULL;
    char *str = NULL;

    current_formula = (formula*)malloc(sizeof(formula));
    first_clause = NULL;
    last = NULL;
    map_all->tot = 0;

    while ((tot_char = portable_getline(&str, &char_in, stdin)) != -1) {
        (void)tot_char;
        if (first == false) {
            new = create_clause();
            token = strtok(str, delimiter);
            while (token != NULL)
            {
                new_variable = create_variable();

                if (token[0] == '-')
                {
                    new_variable->key = NULL;
                    new_variable->id = get_variable_id(map_all, token + 1);
                    new_variable->a = FALSE;
                }
                else {
                    new_variable->key = NULL;
                    new_variable->id = get_variable_id(map_all, token);
                    new_variable->a = TRUE;
                }

                check_result = check_variable(new_variable, new);
                if (check_result == 0 || check_result == 2)
                {
                    variable_head = new->variables;
                    new->variables = new_variable;
                    new_variable->next = variable_head;
                    if (check_result == 2)
                    {
                        new->variable_state_initial = POSITIVE;
                    }
                    new->unassigned_count++;
                }

                if (check_result == 1)
                {
                    free(new_variable);
                    new_variable = NULL;
                }
                check_result = 0;
                token = strtok(NULL, delimiter);
            }

            if (new != NULL) {
                if (new->variables == NULL) {
                    free_clause(new);
                } else {
                    if (first_clause == NULL) {
                        first_clause = new;
                        last = first_clause;
                    } else {
                        last = append_clause(last, new);
                    }
                }
            }
        }
        else {
            token = strtok(str, delimiter);
            while (token != NULL)
            {
                insert(map_all, token, last_id);
                token = strtok(NULL, delimiter);
                last_id++;
                map_all->tot++;
            }
            total_variables = map_all->tot;
            current_formula->v = initialize_variables(map_all);
            first = false;
        }
    }

    current_formula->first_clause = first_clause;
    current_formula->last = last;
    if (str != NULL)
    {
        free(str);
    }

    free_map(map_all);
    return current_formula;
}

int stack_size(variable *head){
    int size = 0;
    while (head != NULL)
    {
        size++;
        head = head->next;
    }
    return size;
}

void remove_clause_occurrences(occurrence **occ, clause *to_remove){
    variable *app = to_remove->variables;
    occurrence *prev, *curr;
    while (app != NULL)
    {
        curr = occ[app->id];
        prev = NULL;
        while (curr != NULL) {
            if (curr->containing_clause == to_remove) {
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

//in order to manage the correct assignments found this function can modify the stack were each correct assignment is stacked
variable *push_assignment(variable *v,variable *head, variable *to_insert){
    v[to_insert->id].a = to_insert->a;
    if (to_insert == NULL)
        return head;
    to_insert->next = head;
    return to_insert;
}
variable *rollback_assignments(variable *v, int checkpoint, variable *head, occurrence **occ){
    int dim = stack_size(head);
    occurrence *app=NULL;
    while (dim > checkpoint && head != NULL)
    {
        app = occ[head->id];
        while (app != NULL)
        {
            if (app->a != v[head->id].a)
            {
                app->containing_clause->unassigned_count++;
            }
            app = app->next;
        }
        v[head->id].a = UNASSIGNED;
        variable *new_head;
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
unit_node *update_unit_clauses(variable *v, occurrence **occ, unit_queue * list, variable *to_add){
    int id = to_add->id;
    occurrence *app = occ[id];
    unit_node *tail = list->last;
    while (app != NULL)
    {
        if (app->a != v[id].a) {
            app->containing_clause->unassigned_count--;
            if (app->containing_clause->unassigned_count == 1) {
                unit_node *new = (unit_node*)malloc(sizeof(unit_node));
                new->clause = app->containing_clause;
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
void clear_unit_queue(unit_queue *queue) {
    unit_node *curr = queue->head;
    while (curr != NULL) {
        unit_node *tmp = curr->next;
        free(curr);
        curr = tmp;
    }
    queue->head = NULL;
    queue->last = NULL;
}

//evaluate the clause positive if at least one variable assignment is satisfied
clause_state evaluate_clause(variable *v, clause *node){
    variable *tmp = node->variables;
    clause_state state = NEGATIVE;
    while (tmp != NULL)
    {

        if (v[tmp->id].a == tmp->a)
        {
            return POSITIVE;
        }
        if (v[tmp->id].a == UNASSIGNED)
        {
            state = NOT_DECIDED;
        }

       tmp = tmp->next;
    }

    if (state == NOT_DECIDED)
    {
        return state;
    }
    return state;
}

//evaluate the formula itself, so it evaluate every single clause if true
var_state evaluate_formula(clause *head, variable *v){
    clause_state clause_state_real_state;
    bool formula_satisfied =true;
    while (head != NULL)
    {
        if (head->variable_state_initial != POSITIVE)
        {
            clause_state_real_state = evaluate_clause(v, head);

            if (clause_state_real_state == NOT_DECIDED)
            {
                formula_satisfied = false;
            }
            if (clause_state_real_state == NEGATIVE)
            {
                return CONFLICT;
            }
        }
        head = head->next;

    }
    if (formula_satisfied == true)
    {
        return SATISFIED;
    }
    else{
        return NOT_RESOLVED;
    }
}

variable *first_unassigned_variable(variable *v){
    for (int i = 0; i < total_variables; i++)
    {
        if (v[i].a == UNASSIGNED)
        {
            variable *result;
            result = create_variable();
            result->a = TRUE;
            result->id = i;
            return result;
        }
    }
    return NULL;
}

//MOMs heuristic, slightly different from the original is the count for the score

variable * choose_variable(clause *head, variable *vect, polarity_counts *counters){
    int k =-1, num_un = 0;
    clause_state clause_state_real_state;
    clause *tmp = head;
    variable *aux = NULL, *result = NULL;
    int neg, pos, best_id = -1;
    double score, best = -1.0;
    while (tmp != NULL)
    {
        num_un = 0;
        if (tmp->variable_state_initial != POSITIVE)
        {
            clause_state_real_state = evaluate_clause(vect, tmp);
            if (clause_state_real_state != POSITIVE)
            {
                num_un = tmp->unassigned_count;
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
        return first_unassigned_variable(vect);
    }

    for (int i = 0; i < total_variables; i++)
    {
        counters[i].neg = 0;
        counters[i].pos = 0;
    }
    if (counters == NULL)
    {
        return first_unassigned_variable(vect);
    }
    tmp = head;
    while (tmp != NULL)
    {
        if (tmp->variable_state_initial != POSITIVE)
        {
            clause_state_real_state = evaluate_clause(vect, tmp);

            if ((clause_state_real_state != POSITIVE) && (tmp->unassigned_count == k))
            {
                aux = tmp->variables;
                while (aux != NULL)
                {
                    if (vect[aux->id].a == UNASSIGNED)
                    {
                        if (aux->id >= 0 && aux->id < total_variables)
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
    for (int i = 0; i < total_variables; i++)
    {
        neg = counters[i].neg;
        pos = counters[i].pos;

        if ((neg + pos)  == 0)
            continue;

        // Compute the MOMs-inspired score.

        score = (neg + pos) * (1<<k) + (pos * neg);
        if (score > best)
        {
            best = score;
            best_id = i;
        }
    }
    if (best_id < 0 || best_id > total_variables)
    {

        return first_unassigned_variable(vect);
    }
    result = create_variable();
    result->id = best_id;
    if (counters[best_id].neg <= counters[best_id].pos)
    {
        result->a = TRUE;
    }
    else{
        result->a = FALSE;
    }
    return result;
}

//dpll algorithm itself
solver_state *dpll_recursive(clause *head, variable *vect, solver_state *variable_state_part, polarity_counts *counters, occurrence **occ, unit_queue *units){
    var_state s;
    variable *stack = variable_state_part->stack_head;
    unit_node *next_unit = NULL;
    unit_node *unit = units->head, *tail = units->last;
    variable *selected_variable = NULL, *app = NULL;
    assignment a;
    int app_id;
    int current_depth = stack_size(stack);
    int post_propagation_depth;
    while(unit != NULL){
        app = unit->clause->variables;
        while (app != NULL)
        {
            if (vect[app->id].a == app->a)
            {
                break;
            }
            if (vect[app->id].a == UNASSIGNED)
            {
                vect[app->id].a = app->a;
                variable *result = create_variable();
                result->id = app->id;
                result->a = app->a;
                stack = push_assignment(vect, stack, result);
                tail = update_unit_clauses(vect, occ, units, result);
                units->last = tail;
                break;
            }
            app = app->next;
        }
        if (app == NULL)
        {
            stack = rollback_assignments(vect, current_depth, stack, occ);
            clear_unit_queue(units);
            variable_state_part->sat = false;
            variable_state_part->stack_head = stack;
            return variable_state_part;
        }

        next_unit = unit->next;
        free(unit);
        units->head = next_unit;
        if (next_unit == NULL) {
            units->last = NULL;
        }
        unit = next_unit;
    }

    s = evaluate_formula(head, vect);

    if (s == CONFLICT)
    {
        stack = rollback_assignments(vect, current_depth, stack, occ);
        clear_unit_queue(units);
        variable_state_part->sat = false;
        variable_state_part->stack_head = stack;
        return variable_state_part;
    }
    if (s == SATISFIED)
    {
        variable_state_part->sat = true;
        variable_state_part->stack_head = stack;
        return variable_state_part;
    }
    post_propagation_depth = stack_size(stack);
    selected_variable = choose_variable(head, vect, counters);
    if (selected_variable == NULL)
    {
        stack = rollback_assignments(vect, current_depth, stack, occ);
        clear_unit_queue(units);
        variable_state_part->sat = false;
        variable_state_part->stack_head = stack;
        return variable_state_part;
    }

    // Preserve the selected assignment for the alternate branch.
    app_id = selected_variable->id;
    a = selected_variable->a;

    variable_state_part->stack_head = push_assignment(vect, stack, selected_variable);
    tail = update_unit_clauses(vect, occ, units, selected_variable);
    units->last = tail;
    variable_state_part = dpll_recursive(head, vect, variable_state_part, counters, occ, units);

    stack = variable_state_part->stack_head;
    if (variable_state_part->sat == true)
    {
        return variable_state_part;
    }

    stack = rollback_assignments(vect, post_propagation_depth, stack, occ);
    clear_unit_queue(units);
    selected_variable = NULL;

    if (a == FALSE)
    {
       selected_variable = create_variable();
       selected_variable->id = app_id;
       selected_variable->a = TRUE;
       stack = push_assignment(vect, stack, selected_variable);
       tail = update_unit_clauses(vect, occ, units, selected_variable);
    }

    else if (a == TRUE)
    {
       selected_variable = create_variable();
       selected_variable->id = app_id;
       selected_variable->a = FALSE;
       stack = push_assignment(vect, stack, selected_variable);
       tail = update_unit_clauses(vect, occ, units, selected_variable);
    }

    variable_state_part->stack_head = stack;
    units->last = tail;
    variable_state_part = dpll_recursive(head, vect, variable_state_part, counters, occ, units);

    if (variable_state_part->sat == true)
    {
        return variable_state_part;
    }

    variable_state_part->stack_head = rollback_assignments(vect, current_depth, variable_state_part->stack_head, occ);
    clear_unit_queue(units);
    variable_state_part->sat = false;
    return variable_state_part;

}

//dpll algorithm iterator, the heart of this SAT sdolver
void dpll(variable *vect, formula *current_formula){

    clause *head = current_formula->first_clause;
    solver_state *search_result = (solver_state*)malloc(sizeof(solver_state));
    unit_queue *units = (unit_queue*)malloc(sizeof(unit_queue));
    search_result->stack_head = NULL;
    search_result->sat =false;
    bool first = true;
    int attempt_number = 1;
    polarity_counts *counters = (polarity_counts*)calloc(total_variables, sizeof(polarity_counts));

    //this is one of the first optimization, i use an occurrences list that tracks all the clauses with that 
    occurrence **occ = (occurrence**)calloc(total_variables, sizeof(occurrence*));

    clause *current_clause = current_formula->first_clause;
    while (current_clause != NULL) {
        variable *current_variable = current_clause->variables;
        int literal_count = 0;

        while (current_variable != NULL) {

            occurrence *new_occurrence = (occurrence*)malloc(sizeof(occurrence));
            new_occurrence->containing_clause = current_clause;
            new_occurrence->a = current_variable->a;
            new_occurrence->next = occ[current_variable->id];
            occ[current_variable->id] = new_occurrence;
            literal_count++;
            current_variable = current_variable->next;
        }
        current_clause->unassigned_count = literal_count;
        current_clause = current_clause->next;
        }
    units->head = NULL;
    units->last = NULL;

    // Start the recursive search; unit assignments are propagated within dpll_recursive().
    do
    {
        search_result = dpll_recursive(head, vect, search_result, counters, occ, units);
        free_stack(search_result->stack_head);
        search_result->stack_head = NULL;
        if (search_result->sat == true)
        {
           break;
        }
        else{
            clause *to_remove = current_formula->last;
            if (to_remove != NULL)
            {
                current_formula->last = to_remove->prev;
                if (current_formula->last != NULL)
                {
                    current_formula->last->next =NULL;
                }
                else{
                    current_formula->first_clause = NULL;
                }
                remove_clause_occurrences(occ, to_remove);
                free_clause(to_remove);
            }
        }
        if (first == true)
        {
            printf("KO\n");
            first = false;
        }

        printf("-%d\n", attempt_number);
        attempt_number++;

    } while (search_result->sat == false);
    free_occurrences(occ);
    free(occ);
    free(units);
    free(counters);
    free(search_result);
    return;

}
int main(int argc, char const *argv[])
{
    hashmap *all_variables_map;
    variable *vect;
    formula *current_formula;
    all_variables_map = create();
    /* Initialize the formula. */

    current_formula = initialize_formula(all_variables_map);
    vect = current_formula->v;
    if (current_formula == NULL)
        return 0;

    dpll(vect, current_formula);
    printf("OK\n");
    /* Free allocated memory */
    free_clauses(current_formula->first_clause);
    free(vect);
    free(current_formula);
    return 0;
}