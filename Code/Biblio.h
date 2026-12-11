#ifndef BIBLIO_H
#define BIBLIO_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <unistd.h>
#define couleur(param) printf("\033[%sm",param)
#define MAX_YEAR 2024
#define MIN_YEAR 2005
#define NB_YEARS 20

// accident's structure
typedef struct{
    int year;
    int collision_id;
    char* vehicle_id;
    int location;
    int user_type;
    int severity;
    int gender;
    int birth_year;
    int purpose;
}Accident;

//YEAR_DATA's structure
typedef struct {
    int year;
    int nb_accidents;
    int nb_uninjured;
    int nb_deaths;
    int nb_seriously_injured;
    int nb_minor_injuries;
    long* ids_temp;
    int nb_rows;
    int capacity;
}Tab;
// AGE_DATA's structure
typedef struct Age{
    int age;
    int walker;
    int driver;
    int passenger;
    int male;
    int female;
    struct Age* next;
}Age;

typedef struct Gen{
    int gen;
    int walker;
    int driver;
    int passenger;
    int male;
    int female;
    struct Gen* next;
}Gen;

typedef struct Node{
    Accident accident;
    struct Node* next;
}Node;

//CRASH_DATA's structure
typedef struct Victim {
    int user_type;
    int gender;
    int age;
    int severity;
    struct Victim* next;
} Victim;

typedef struct Vehicle {
    char vehicle_id[32];
    int purpose;
    Victim* victims;
    struct Vehicle* next;
} Vehicle;

typedef struct Leaf{
    long long key;     
    int year;
    long collision_id;
    Vehicle* vehicles;
    int eq;
    struct Leaf* ls;
    struct Leaf* rs;
}Leaf;

int get_int_or_long(int choice);
#endif
