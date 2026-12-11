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

// Create a new victim node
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

// Add a victim at the end of a vehicle's victim list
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

// Find a vehicle in an accident, or create it if not found
Vehicle* find_or_add_vehicle(Leaf* crash, char* vehicle_id, int purpose){
    Vehicle* cur = crash->vehicles;
    Vehicle* prev = NULL;

    while(cur != NULL){
        if(strcmp(cur->vehicle_id, vehicle_id) == 0){
            // Update trip purpose if a passenger line was read before the driver line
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

// Create a new AVL node (1 node = 1 accident)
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
    int eq_p = pivot->eq;
    a->rs = pivot->ls;
    pivot->ls = a;
    a->eq = eq_a - max_int(eq_p, 0) - 1;
    pivot->eq = min_int(min_int(eq_a - 2, eq_a + eq_p - 2), eq_p - 1);

    return pivot;
}

Leaf* rotate_right(Leaf* a){
    Leaf* pivot = a->ls;
    int eq_a = a->eq;
    int eq_p = pivot->eq;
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

// Rebalance AVL node if eq == 2 or eq == -2
Leaf* balance_avl(Leaf* a){
    if(a->eq >= 2){
        if(a->rs->eq >= 0){
            return rotate_left(a);
        }else{
            return double_rotate_left(a);
        }
    }else if(a->eq <= -2){
        if(a->ls->eq <= 0){
            return rotate_right(a);
        }else{
            return double_rotate_right(a);
        }
    }
    return a;
}

// Insert an accident into the AVL (or add a victim if the accident already exists)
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
        // The accident already exists: just add the vehicle/victim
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

// Search an accident by key in the AVL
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

// Read the CSV file and build the AVL tree
Leaf* load_crash_data(char* filename){
    FILE* f = fopen(filename, "r");
    if(f == NULL){
        printf("Erreur ouverture fichier crash data\n");
        exit(3);
    }

    char line[512];
    if(fgets(line, sizeof(line), f) == NULL){
        printf("Le fichier est vide\n");
        fclose(f);
        exit(4);
    }

    Leaf* root = NULL;
    int h = 0;

    int year, location, user_type, severity, gender, birth_year, purpose;
    long collision_id;
    char vehicle_id[64];

    while(fgets(line, sizeof(line), f) != NULL){
       for (int i = 0; line[i] != '\0'; i++) {
            if (line[i] == ';') {
                line[i] = ' ';
            }
        }
        int res = sscanf(line, "%d %ld %s %d %d %d %d %d %d", &year, &collision_id, vehicle_id, &location, &user_type, 
                        &severity, &gender, &birth_year, &purpose);
        
        if(res < 9){
            continue;
        }

        long long key = (long long)year * 100000000 + collision_id;
        int age = year - birth_year;
        if(birth_year <= 0 || age < 0){
            age = -1;
        }
        h = 0;
        root = insert_avl(root, key, year, collision_id, vehicle_id, purpose, user_type,
                        gender, age, severity, &h);
    }
    fclose(f);
    return root;
}


void display_crash(Leaf* crash){
    if(crash == NULL){
        printf("\nAucun accident trouvé avec ces identifiants\n");
        return;
    }
    printf("\n========================================\n");
    printf("Accident %d - ID %ld (Cle : %lld)\n", crash->year, crash->collision_id, crash->key);
    printf("========================================\n");

    Vehicle* veh = crash->vehicles;
    while(veh != NULL){
        printf("\nVehicule [%s] - Trajet : ", veh->vehicle_id);
        if(veh->purpose == 1){
            printf("Domicile - Travail\n");
        }else if(veh->purpose == 2){
            printf("Domicile - école\n");
        }else if(veh->purpose == 3){
            printf("Courses\n");
        }else if(veh->purpose == 4){
            printf("Déplacement professionnel\n");
        }else if(veh->purpose == 5){
            printf("Loisirs\n");
        }else if(veh->purpose >= 6){
            printf("Autre\n");
        }else{
            printf("Non renseigné\n");
        }

        Victim* vic = veh->victims;
        int num = 1;
        while(vic != NULL){
            printf("   Victime %d : ", num);
            if(vic->user_type == 1){
                printf("Conducteur | ");
            }else if(vic->user_type == 2){
                printf("Passager | ");
            }else if(vic->user_type == 3){
                printf("Pieton | ");
            }else{
                printf("Autre | ");
            }

            if(vic->gender == 1){
                printf("Homme | ");
            }else if(vic->gender == 2){
                printf("Femme | ");
            }else{
                printf("Genre inconnu | ");
            }

            if(vic->age >= 0){
                printf("%d ans | ", vic->age);
            }else{
                printf("Age inconnu | ");
            }

            if(vic->severity == 1){
                printf("Indemne\n");
            }else if(vic->severity == 2){
                printf("Tué\n");
            }else if(vic->severity == 3){
                printf("Blessé grave\n");
            }else if(vic->severity == 4){
                printf("Blessé léger\n");
            }else{
                printf("Gravité inconnue\n");
            }

            vic = vic->next;
            num++;
        }
        veh = veh->next;
    }
    printf("========================================\n");
}

// Free all memory allocated for the AVL and its linked lists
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

// Menu for CRASH_DATA mode
void menu_crash_data(char* filename) {
    printf("Chargement des données en cours...\n");
    Leaf* root = load_crash_data(filename);
    printf("Chargement terminé !\n");

    int choice = -1;
    int year = 0;
    long collision_id = 0;

    while (choice != 0) {
        printf("\n====== MENU CRASH DATA ======\n");
        printf("1. Rechercher un accident\n");
        printf("0. Quitter\n");
        printf("Veuillez faire votre choix : ");

        choice = get_int();

        if (choice == 1) {
            do {
                printf("Entrez l'année de l'accident (ex: 2005) : ");
                year = get_int();
                if (year < MIN_YEAR || year > MAX_YEAR) {
                    printf("Année invalide, veuillez entrer une année entre %d et %d.\n", MIN_YEAR, MAX_YEAR);
                }
            } while (year < MIN_YEAR || year > MAX_YEAR);

            do {
                printf("Entrez l'ID de l'accident (ex: 1 ou 00000001) : ");
                collision_id = get_long();
                if (collision_id <= 0) {
                    printf("ID invalide, veuillez entrer un nombre positif.\n");
                }
            } while (collision_id <= 0);

            long long key = (long long)year * 100000000 + collision_id;
            Leaf* found = search_avl(root, key);
            display_crash(found);
        } else if (choice != 0) {
            printf("Choix incorrect, veuillez réessayer.\n");
        }
    }
    free_avl(root);
}
