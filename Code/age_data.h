#ifndef AGE_DATA_H
#define AGE_DATA_H
#include "Biblio.h"

void aff_generation(int n);
void aff_type(Age* age, Gen* gen, int sort, int type, int max_walker, int max_driver, int max_passenger, int max_male, int max_female);
void pyramid(Age* age, Gen* gen, int sort, int type);
int main_ask(int ask);
void free_node(Node* node);
void free_age(Age* age);
void free_gen(Gen* gen);
int class_gen(int val);
Age* crea_age(Node* node, Age* age);
Gen* crea_gen(Node* node, Gen* gen);
void crea_age_and_gen(Node* node, Age** id_age, Gen** id_gen);
Node* crea_node(Accident accident, Node* node);
void menu_age_data(char* filename);

#endif
