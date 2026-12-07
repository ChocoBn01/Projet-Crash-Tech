#include "crash_data.h"

int min_int(int a, int b) {
    if (a < b) {
        return a;
    }
    return b;
}

int max_int(int a, int b) {
    if (a > b) {
        return a;
    }
    return b;
}


Victim* create_victim(int user_type, int gender, int age, int severity) {
    Victim* v = malloc(sizeof(Victim));
    if (v == NULL) {
        printf("Erreur allocation memoire victime\n");
        exit(1);
    }
    v->user_type = user_type;
    v->gender = gender;
    v->age = age;
    v->severity = severity;
    v->next = NULL;
    return v;
}


void add_victim(Vehicle* veh, int user_type, int gender, int age, int severity) {
    Victim* v = create_victim(user_type, gender, age, severity);
    if (veh->victims == NULL) {
        veh->victims = v;
    } else {
        Victim* cur = veh->victims;
        while (cur->next != NULL) {
            cur = cur->next;
        }
        cur->next = v;
    }
}

Vehicle* find_or_add_vehicle(Leaf* crash, char* vehicle_id, int purpose){
    Vehicle* cur = crash->vehicle;
    Vehicle* prev = NULL;

    while(cur != NULL){
        if(strcmp(cur->vehicle_id, vehicle_id) == 0){
            if(cur->purpose <= 0 && purpose > 0){
                cur->purpose = purpose;
            }
            return cur;
        }
        prev = cur;
        cur = cur->next;
    }
    Vehicle* new_veh = malloc(sizeof(Vehicle));
    if(new_veh == NULL){
        printf("Erreur allocation mémoire véhicule\n");
        exit(1);
    }
    strncpy(new_veh->vehicle_id, vehicle_id, 31);
    new_veh->vehicle_id[31] = '\0';
    new_veh->purpose = purpose;
    new_veh->victims = NULL;
    new_veh->next = NULL;

    if(prev == NULL){
        crash->vehicles = new_veh;
    }else{
        prev->next = new_veh;
    }
    return new_veh;
}

Leaf* create_leaf(long long key, int year, long collision_id){
    Leaf* node = malloc(sizeof(Leaf));
    if(node == NULL){
        printf("Erreur allocation mémoire\n");
        exit(2);
    }
    node->key = key;
    node->year = year;
    node->collision_id = collision_id;
    node->vehicles = NULL;
    node->eq = 0;
    node->ls = NULL;
    node->rs = NULL;
    return node;
}





Leaf* rotate_left(Leaf* a){
    Leaf* pivot = a->rs;
    int eq_a = a->eq;
    int eq_p = pivot->equilibre;
    a->rs = pivot->ls;
    pivot->ls = a;
    a->eq = eq_a - max_int(eq_p, 0) - 1;
    pivot->eq = min_int(min_int(eq_a - 2, eq_a + eq_p - 2), eq_p - 1);

    return pivot;
}

Leaf* rotate_right(Leaf* a){
    Leaf* pivot = a->ls;
    int eq_a = a->eq;
    int eq_p = pivot->equilibre;
    a->ls = pivot->rs;
    pivot->rs = a;
    a->eq = eq_a - min_int(eq_p, 0) + 1;
    pivot->eq = max_int(max_int(eq_a + 2, eq_a + eq_p + 2), eq_p + 1);

    return pivot;
}

Leaf* double_rotate_right(Leaf* a){
    a->ls = rotate_left(a->ls);
    return rotate_right(a);
}


Leaf* double_rotate_left(Leaf* a){
    a->rs = rotate_right(a->rs);
    return rotate_left(a);
}


Leaf* balance_avl(Leaf* a){
    if(a->eq >= 2){
        if(a->rs->eq >= 0){
            return rotate_left(a);
        }else{
            return double_rotate_left(a);
        }
    }else if(a->eq <= -2){
        if(a->ls->eq <= 0){
            return rotate_right(a;)
        }else{
            return double_rotate_right(a);
        }
    }
    return a;
}


Leaf* insert_avl(Leaf* a, long long key, int year, long collision_id,
                char* vehicle_id, int purpose, int user_type,
                int gender, int age, int severity, int* h){
    if(a == NULL){
        *h = 1;
        Leaf* new_node = create_leaf(key, year, collision_id);
        Vehicle* veh = find_or_add_vehicle(new_node, vehicle_id, purpose);
        add_victim(veh, user_type, gender, age, severity);
        return new_node;
    }

    if(key < a->key){
        a->ls = insert_avl(a->ls, key, year, collision_id, vehicle_id,
                           purpose, user_type, gender, age, severity, h);
        *h = -(*h);
    }else if(key > a->key){
        a->rs = insert_avl(a->rs, key, year, collision_id, vehicle_id,
                           purpose, user_type, gender, age, severity, h);
    }else{
        *h = 0;
        Vehicle* veh = find_or_add_vehicle(a, vehicle_id, purpose);
        add_victim(veh, user_type, gender, age, severity);
        return a;
    }

    if(*h != 0){
        a->eq = a->eq + *h;
        a = balance_avl(a);
        if(a->eq == 0){
            *h = 0;
        }else{
            *h = 1;
        }
    }
    return a;
}


Leaf* search_avl(Leaf* a, long long key){
    if(a == NULL){
        return NULL;
    }
    if(key == a->key){
        return a;
    }else if(key < a->key){
        return search_avl(a->ls, key);
    }else{
        return search_avl(a->rs, key);
    }
}


void free_avl(Leaf* a) {
    if (a == NULL) {
        return;
    }
    free_avl(a->ls);
    free_avl(a->rs);

    Vehicle* veh = a->vehicles;
    while (veh != NULL) {
        Victim* vic = veh->victims;
        while (vic != NULL) {
            Victim* next_vic = vic->next;
            free(vic);
            vic = next_vic;
        }
        Vehicle* next_veh = veh->next;
        free(veh);
        veh = next_veh;
    }

    free(a);
}
