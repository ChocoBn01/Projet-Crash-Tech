#ifndef CRASH_DATA_H
#define CRASH_DATA_H

#include "Biblio.h"

int min_int(int a, int b);
int max_int(int a, int b);

Victim* create_victim(int user_type, int gender, int age, int severity);
void add_victim(Vehicle* veh, int user_type, int gender, int age, int severity);
Vehicle* find_or_add_vehicle(Leaf* crash, char* vehicle_id, int purpose);

Leaf* create_leaf(long long key, int year, long collision_id);
Leaf* rotate_left(Leaf* a);
Leaf* rotate_right(Leaf* a);
Leaf* double_rotate_left(Leaf* a);
Leaf* double_rotate_right(Leaf* a);
Leaf* balance_avl(Leaf* a);
Leaf* insert_avl(Leaf* a, long long key, int year, long collision_id,
                 char* vehicle_id, int purpose, int user_type,
                 int gender, int age, int severity, int* h);

Leaf* search_avl(Leaf* a, long long key);
void free_avl(Leaf* a);
Leaf* load_crash_data(char* filename);
void display_crash(Leaf* crash);
void menu_crash_data(char* filename);

#endif
