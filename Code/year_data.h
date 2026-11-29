#ifndef YEAR_DATA_H
#define YEAR_DATA_H

#include "Biblio.h"

void quick_sort(long tab[], int left, int right);
void init_tab(Tab tab[]);
void load_data(char* filename, Tab tab[]);
void display_year(Tab tab[], int year);
void display_best_worst(Tab tab[]);
void menu_year_data(char* filename);

#endif
