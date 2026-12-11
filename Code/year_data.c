#include "year_data.h"

// Sort collision IDs to group identical IDs together
void quick_sort(long tab[], int left, int right) {
    int i = left;
    int j = right;
    long pivot = tab[(left + right) / 2];
    long temp;

    while (i <= j) {
        while (tab[i] < pivot) {
            i++;
        }
        while (tab[j] > pivot) {
            j--;
        }
        if (i <= j) {
            temp = tab[i];
            tab[i] = tab[j];
            tab[j] = temp;
            i++;
            j--;
        }
    }

    if (left < j) {
        quick_sort(tab, left, j);
    }
    if (i < right) {
        quick_sort(tab, i, right);
    }
}

// Initialize the 20 cells of the array (2005 to 2024)
void init_tab(Tab tab[]) {
    for (int i = 0; i < NB_YEARS; i++) {
        tab[i].year = MIN_YEAR + i;
        tab[i].nb_accidents = 0;
        tab[i].nb_uninjured = 0;
        tab[i].nb_deaths = 0;
        tab[i].nb_seriously_injured = 0;
        tab[i].nb_minor_injuries = 0;
        tab[i].ids_temp = NULL;
        tab[i].nb_rows = 0;
        tab[i].capacity = 0;
    }
}

// Reads the CSV file and fills in the table for the 20 years
void load_data(char* filename, Tab tab[]) {
    init_tab(tab);

    FILE* f = fopen(filename, "r");
    if (f == NULL) {
        printf("Erreur ouverture fichier\n");
        exit(1);
    }

    char line[512];
    // Read the first line (the column headers) to skip it
    if (fgets(line, sizeof(line), f) == NULL) {
        printf("Le fichier est vide\n");
        fclose(f);
        exit(2);
    }

    int year, location, user_type, severity, gender, birth_year, purpose;
    long collision_id;
    char vehicle_id[64];

    while (fgets(line, sizeof(line), f) != NULL) {
        for (int i = 0; line[i] != '\0'; i++) {
            if (line[i] == ';') {
                line[i] = ' ';
            }
        }
        int res = sscanf(line, "%d %ld %s %d %d %d %d %d %d",
                         &year, &collision_id, vehicle_id, &location, &user_type,
                         &severity, &gender, &birth_year, &purpose);

        if (res < 6 || year < MIN_YEAR || year > MAX_YEAR) {
            continue;
        }

        // Corresponding cell in the table
        int index = year - MIN_YEAR;

        // Counting by gravity
        if (severity == 1) {
            tab[index].nb_uninjured++;
        } else if (severity == 2) {
            tab[index].nb_deaths++;
        } else if (severity == 3) {
            tab[index].nb_seriously_injured++;
        } else if (severity == 4) {
            tab[index].nb_minor_injuries++;
        }

        // Temporary storage of collision_id to count unique accidents
        if (tab[index].nb_rows >= tab[index].capacity) {
            int new_cap;
            if (tab[index].capacity == 0) {
                new_cap = 100;
            } else {
                new_cap = tab[index].capacity * 2;
            }

            long* tmp = realloc(tab[index].ids_temp, new_cap * sizeof(long));
            if (tmp == NULL) {
                printf("Erreur allocation memoire\n");
                fclose(f);
                exit(5);
            }
            tab[index].ids_temp = tmp;
            tab[index].capacity = new_cap;
        }

        int pos = tab[index].nb_rows;
        tab[index].ids_temp[pos] = collision_id;
        tab[index].nb_rows++;
    }

    fclose(f);

    // For each year, we sort the IDs to count how many are different
    for (int i = 0; i < NB_YEARS; i++) {
        if (tab[i].nb_rows > 0) {
            quick_sort(tab[i].ids_temp, 0, tab[i].nb_rows - 1);

            int unique = 1;
            for (int j = 1; j < tab[i].nb_rows; j++) {
                if (tab[i].ids_temp[j] != tab[i].ids_temp[j - 1]) {
                    unique++;
                }
            }
            tab[i].nb_accidents = unique;
        }
        free(tab[i].ids_temp);
        tab[i].ids_temp = NULL;
    }
}

void display_year(Tab tab[], int year) {
    int index = year - MIN_YEAR;
    int total_victims = tab[index].nb_uninjured + tab[index].nb_deaths
                      + tab[index].nb_seriously_injured + tab[index].nb_minor_injuries;

    printf("\n------ Statistiques pour %d ------\n", year);
    printf("Total accidents : %d\n", tab[index].nb_accidents);
    printf("Nombre total de victimes : %d\n", total_victims);
    printf("   - Indemne : %d\n", tab[index].nb_uninjured);
    printf("   - Morts : %d\n", tab[index].nb_deaths);
    printf("   - Blesse grave : %d\n", tab[index].nb_seriously_injured);
    printf("   - Blesse leger : %d\n", tab[index].nb_minor_injuries);
    printf("----------------------------------------\n");
}

void display_best_worst(Tab tab[]) {
    int best_acc = -1;
    int worst_acc = -1;
    int best_deaths = -1;
    int worst_deaths = -1;

    for (int i = 0; i < NB_YEARS; i++) {
        if (tab[i].nb_accidents == 0) {
            continue;
        }
        if (best_acc == -1 || tab[i].nb_accidents < tab[best_acc].nb_accidents) {
            best_acc = i;
        }
        if (worst_acc == -1 || tab[i].nb_accidents > tab[worst_acc].nb_accidents) {
            worst_acc = i;
        }
        if (best_deaths == -1 || tab[i].nb_deaths < tab[best_deaths].nb_deaths) {
            best_deaths = i;
        }
        if (worst_deaths == -1 || tab[i].nb_deaths > tab[worst_deaths].nb_deaths) {
            worst_deaths = i;
        }
    }

    if (best_acc == -1) {
        printf("\nAucune donnee disponible.\n");
        return;
    }

    printf("\n------ Meilleure et pire annee ------\n");
    printf("Moins d'accidents : %d (%d accidents)\n", tab[best_acc].year, tab[best_acc].nb_accidents);
    printf("Plus d'accidents  : %d (%d accidents)\n", tab[worst_acc].year, tab[worst_acc].nb_accidents);
    printf("Moins de morts    : %d (%d morts)\n", tab[best_deaths].year, tab[best_deaths].nb_deaths);
    printf("Plus de morts     : %d (%d morts)\n", tab[worst_deaths].year, tab[worst_deaths].nb_deaths);
    printf("--------------------------------------\n");
}

// Main Menu for YEAR_DATA Mode
void menu_year_data(char* filename) {
    Tab tab[NB_YEARS];
    load_data(filename, tab);

    int choice = -1;
    int year = 0;

    while (choice != 0) {
        printf("\n====== MENU YEAR DATA ======\n");
        printf("1. Voir les statistiques pour un an (2005-2024)\n");
        printf("2. Voir la meilleure et la pire annee\n");
        printf("0. Quitter\n");
        printf("Veuillez faire votre choix : ");

        if (scanf("%d", &choice) != 1) {
            printf("Erreur de saisie\n");
            exit(3);
        }
        if (choice == 1) {
            do {
                printf("Entrer une annee entre 2005 et 2024 : ");
                if (scanf("%d", &year) != 1) {
                    printf("Erreur de saisie\n");
                    exit(4);
                }
            } while (year < MIN_YEAR || year > MAX_YEAR);
            display_year(tab, year);
        } else if (choice == 2) {
            display_best_worst(tab);
        } else if (choice != 0) {
            printf("Choix incorrect, veuillez reessayer.\n");
        }
    }
}
