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
