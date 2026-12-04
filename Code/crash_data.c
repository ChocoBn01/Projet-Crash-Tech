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
