#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <unistd.h>
#define couleur(param) printf("\033[%sm",param)
#define MIN_YEAR 2005
#define MAX_YEAR 2024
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
typedef struct Node{
    Accident accident;
    struct Node* next;
}Node;

//CRASH_DATA's structure
typedef struct Leaf{
    Accident accident;
    int eq;
    struct Leaf* ls;
    struct Leaf* rs;
}Leaf;

