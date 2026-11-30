#include "Biblio.h"

void aff_generation(int n){
    if(n==0){
        printf(" Generation missionnaire [1860-1882] ");
    }
    else if(n==1){
        printf("Generation perdue [1883-1900] ");
    }
    else if(n==2){
        printf("Generation grandiose [1901-1927] ");
    }
    else if(n==3){
        printf("Generation silencieuse [1928-1945] ");
    }
    else if(n==4){
        printf("Baby-Boomers [1946-1964] ");
    }
    else if(n==5){
        printf("Generation X [1965-1980] ");
    }
    else if(n==6){
        printf("Generation Y (Millenials)[1981-1996] ");
    }
    else if(n==7){
        printf("Generation Z [1997-2012] ");
    }
    else if(n==8){
        printf("Generation Alpha [2013-2024] ");
    }
}

void aff_type(Age* age, Gen* gen, int sort, int type, int max_walker, int max_driver, int max_passenger, int max_male, int max_female){
    int value=0;
    int max=0;
    if(gen==NULL){
        Age* p=age;
        printf("\n\n\nPiramides des ages en fonction ");
        if(sort==1){
            if(type==1){
                max=max_walker;
                printf("du pourcentage de pietons :\n\n");
                while(p!=NULL){
                    value=10000*p->walker;
                    printf("%d ans  | %d ou %d %%| :[", p->age, p->walker, (p->walker*100)/max);
                    for(int i=0; i<value; i++){
                        printf("###");
                    }
                    printf("\n");
                    p=p->next;
                }
            }
            else if(type==2){
                max=max_driver;
                printf("du pourcentage de pietons :\n\n");
                while(p!=NULL){
                    value=10000*p->driver;
                    printf("%d ans  | %d ou %d %%| :[", p->age, p->driver, (p->driver*100)/max);
                    for(int i=0; i<value; i++){
                        printf("###");
                    }
                    printf("\n");
                    p=p->next;
                }
            }
            else{
                max=max_passenger;
                printf("du pourcentage de pietons :\n\n");
                while(p!=NULL){
                    value=10000*p->passenger;
                    printf("%d ans  | %d ou %d %%| :[", p->age, p->passenger, (p->passenger*100)/max);
                    for(int i=0; i<value; i++){
                        printf("###");
                    }
                    printf("\n");
                    p=p->next;
                }
            }
        }
        else{
            if(type==1){
                max=max_male;
                printf("du pourcentage de pietons :\n\n");
                while(p!=NULL){
                    value=10000*p->male;
                    printf("%d ans  | %d ou %d %%| :[", p->age, p->male, (p->male*100)/max);
                    for(int i=0; i<value; i++){
                        printf("###");
                    }
                    printf("\n");
                    p=p->next;
                }
            }
            else{
                max=max_female;
                printf("du pourcentage de pietons :\n\n");
                while(p!=NULL){
                    value=10000*p->female;
                    printf("%d ans  | %d ou %d %%| :[", p->age, p->female, (p->female*100)/max);
                    for(int i=0; i<value; i++){
                        printf("###");
                    }
                    printf("\n");
                    p=p->next;
                }
            }
        }
    }
    else{
        Gen* p=gen;
        printf("\n\n\nPiramides des ages en fonction ");
        if(sort==1){
            if(type==1){
                max=max_walker;
                printf("du pourcentage de pietons :\n\n");
                while(p!=NULL){
                    value=10000*p->walker;
                    aff_generation(p->gen);
                    printf(" | %d ou %d %%| :[", p->walker, (p->walker*100)/max);
                    for(int i=0; i<value; i++){
                        printf("###");
                    }
                    printf("\n");
                    p=p->next;
                }
            }
            else if(type==2){
                max=max_driver;
                printf("du pourcentage de pietons :\n\n");
                while(p!=NULL){
                    value=10000*p->driver;
                    aff_generation(p->gen);
                    printf(" | %d ou %d %%| :[", p->driver, (p->driver*100)/max);
                    for(int i=0; i<value; i++){
                        printf("###");
                    }
                    printf("\n");
                    p=p->next;
                }
            }
            else{
                max=max_passenger;
                printf("du pourcentage de pietons :\n\n");
                while(p!=NULL){
                    value=10000*p->passenger;
                    aff_generation(p->gen);
                    printf(" | %d ou %d %%| :[", p->passenger, (p->passenger*100)/max);
                    for(int i=0; i<value; i++){
                        printf("###");
                    }
                    printf("\n");
                    p=p->next;
                }
            }
        }
        else{
            if(type==1){
                max=max_male;
                printf("du pourcentage de pietons :\n\n");
                while(p!=NULL){
                    value=10000*p->male;
                    aff_generation(p->gen);
                    printf(" | %d ou %d %%| :[", p->male, (p->male*100)/max);
                    for(int i=0; i<value; i++){
                        printf("###");
                    }
                    printf("\n");
                    p=p->next;
                }
            }
            else{
                max=max_female;
                printf("du pourcentage de pietons :\n\n");
                while(p!=NULL){
                    value=10000*p->female;
                    printf(" | %d ou %d %%| :[", p->female, (p->female*100)/max);
                    for(int i=0; i<value; i++){
                        printf("###");
                    }
                    printf("\n");
                    p=p->next;
                }
            }
        }
    }
}

void pyramid(Age* age, Gen* gen,  int sort, int type){
    int max_walker=0;
    int max_driver=0;
    int max_passenger=0;
    int max_male=0;
    int max_female=0;
    if(gen==NULL){
        Age* p=age;
        while(p!=NULL){
            max_walker+=p->walker;
            max_driver+=p->driver;
            max_passenger+=p->passenger;
            max_male+=p->male;
            max_female+=p->female;
            p=p->next;
        }
        aff_type(age, gen, sort, type, max_walker, max_driver, max_passenger, max_male, max_female);
    }
    else{
        Gen* p=gen;
        while(p!=NULL){
            max_walker+=p->walker;
            max_driver+=p->driver;
            max_passenger+=p->passenger;
            max_male+=p->male;
            max_female+=p->female;
            p=p->next;
        }
        aff_type(age, gen, sort, type, max_walker, max_driver, max_passenger, max_male, max_female);
    }
}

int main_ask(int ask){
    int verif=0;
    int ans=-1;
    if(ask==1){
        while(verif==0){
            printf("\n\n\nDe quel maniere voulez vous trier les donnees :\n          -En fonction de l'age  [tapez 1]\n          -En fonction de la generation  [tapez 2]\n          -Quitter [tapez 0]");
            scanf("%d", &ans);
            if(ans==0||ans==1||ans==2){
                verif=1;
            }
        }
    }
    else if(ask==2){
        while(verif==0){
            printf("\n\n\nQue voulez vous analyser :\n          -Statistique en fonction du type de personne(pieton, passager ou conduteur)  [tapez 1]\n          -Statistique en fonction du genre  [tapez 2]\n          -Quitter [tapez 0]");
            scanf("%d", &ans);
            if(ans==0||ans==1||ans==2){
                verif=1;
            }
        }
    }
    else if(ask==3){
        while(verif==0){
            printf("\n\nDe quel type de personne voulez vous les infos :\n          -Les pietons  [tapez 1]\n          -Les conducteurs  [tapez 2]\n          -Les passagers  [tapez 3]\n          -Quitter  [tapez 0]");
            scanf("%d", &ans);
            if(ans==1||ans==2||ans==3||ans==0){
                verif=1;
            }
        }
    }
    else{
        while(verif==0){
            printf("\n\nDe quel sexe voulez vous les infos :\n          -Les hommes  [tapez 1]\n          -Les femmes  [tapez 2]\n          -Quitter  [tapez 0]");
            scanf("%d", &ans);
            if(ans==1||ans==2||ans==0){
                verif=1;
            }
        }
    }
    return ans;
}
void free_node(Node* node){
    if(node==NULL){
        return;
    }
    free_node(node->next);
    free(node);
}
void free_age(Age* age){
    if(age==NULL){
        return;
    }
    free_age(age->next);
    free(age);
}
void free_gen(Gen* gen){
    if(gen==NULL){
        return;
    }
    free_gen(gen->next);
    free(gen);
}
int class_gen(int val){
    if(val >= 1860 && val <= 1882){
        return 0;
    }
    else if(val >= 1883 && val <= 1900){
        return 1;
    }
    else if(val >= 1901 && val <= 1927){
        return 2;
    }
    else if(val >= 1928 && val <= 1945){
        return 3;
    }
    else if(val >= 1946 && val <= 1964){
        return 4;
    }
    else if(val >= 1965 && val <= 1980){
        return 5;
    }
    else if(val >= 1981 && val <= 1996){
        return 6;
    }
    else if(val >= 1997 && val <= 2012){
        return 7;
    }
    else if(val >= 2013 && val <= 2024){
        return 8;
    }
    return -1;
}
Age* crea_age(Node* node, Age* age){
    if(age==NULL){
        Age* new=malloc(sizeof(Age));
        new->age=2024-node->accident.birth_year;
        if(node->accident.user_type==1){
            new->walker=0;
            new->driver=1;
            new->passenger=0;
        }
        else if(node->accident.user_type==2){
            new->walker=0;
            new->driver=0;
            new->passenger=1;
        }
        else{
            new->walker=1;
            new->driver=0;
            new->passenger=0;
        }
        if(node->accident.gender==1){
            new->male=1;
            new->female=0;
        }
        else{
            new->male=0;
            new->female=1;
        }
        new->next=NULL;
        return new;
    }
    else{
        Age* p=age;
        int age_val=2024-node->accident.birth_year;
        if(age_val<p->age){
            Age* new=malloc(sizeof(Age));
            new->age=2024-node->accident.birth_year;
            if(node->accident.user_type==1){
                new->walker=0;
                new->driver=1;
                new->passenger=0;
            }
            else if(node->accident.user_type==2){
                new->walker=0;
                new->driver=0;
                new->passenger=1;
            }
            else{
                new->walker=1;
                new->driver=0;
                new->passenger=0;
            }
            if(node->accident.gender==1){
                new->male=1;
                new->female=0;
            }
            else{
                new->male=0;
                new->female=1;
            }
            new->next=age;
            return new;
        }
        else{
            while(p!=NULL){
                if(p->age==age_val){
                    if(node->accident.user_type==1){
                        p->driver++;
                    }
                    else if(node->accident.user_type==2){
                        p->passenger++;
                    }
                    else{
                        p->walker++;
                    }
                    if(node->accident.gender==1){
                        p->male++;
                    }
                    else{
                        p->female++;
                    }
                    return age;
                }
                else if(p->next==NULL || (p->next)->age>age_val){
                    Age* new=malloc(sizeof(Age));
                    new->age=2024-node->accident.birth_year;
                    if(node->accident.user_type==1){
                        new->walker=0;
                        new->driver=1;
                        new->passenger=0;
                    }
                    else if(node->accident.user_type==2){
                        new->walker=0;
                        new->driver=0;
                        new->passenger=1;
                    }
                    else{
                        new->walker=1;
                        new->driver=0;
                        new->passenger=0;
                    }
                    if(node->accident.gender==1){
                        new->male=1;
                        new->female=0;
                    }
                    else{
                        new->male=0;
                        new->female=1;
                    }
                    new->next=p->next;
                    p->next=new;
                    return age;
                }
            }
        }
    }
}
Gen* crea_gen(Node* node, Gen* gen){
    if(gen==NULL){
        Gen* new=malloc(sizeof(Gen));
        new->gen=node->accident.birth_year;
        if(node->accident.user_type==1){
            new->walker=0;
            new->driver=1;
            new->passenger=0;
        }
        else if(node->accident.user_type==2){
            new->walker=0;
            new->driver=0;
            new->passenger=1;
        }
        else{
            new->walker=1;
            new->driver=0;
            new->passenger=0;
        }
        if(node->accident.gender==1){
            new->male=1;
            new->female=0;
        }
        else{
            new->male=0;
            new->female=1;
        }
        new->next=NULL;
        return new;
    }
    else{
        Gen* p=gen;
        int gen_val=node->accident.birth_year;
        if(gen_val<p->gen){
            Gen* new=malloc(sizeof(Gen));
            new->gen=node->accident.birth_year;
            if(node->accident.user_type==1){
                new->walker=0;
                new->driver=1;
                new->passenger=0;
            }
            else if(node->accident.user_type==2){
                new->walker=0;
                new->driver=0;
                new->passenger=1;
            }
            else{
                new->walker=1;
                new->driver=0;
                new->passenger=0;
            }
            if(node->accident.gender==1){
                new->male=1;
                new->female=0;
            }
            else{
                new->male=0;
                new->female=1;
            }
            new->next=gen;
            return new;
        }
        else{
            while(p!=NULL){
                if(p->gen==gen_val){
                    if(node->accident.user_type==1){
                        p->driver++;
                    }
                    else if(node->accident.user_type==2){
                        p->passenger++;
                    }
                    else{
                        p->walker++;
                    }
                    if(node->accident.gender==1){
                        p->male++;
                    }
                    else{
                        p->female++;
                    }
                    return gen;
                }
                else if(p->next==NULL || (p->next)->gen>gen_val){
                    Gen* new=malloc(sizeof(Gen));
                    new->gen=node->accident.birth_year;
                    if(node->accident.user_type==1){
                        new->walker=0;
                        new->driver=1;
                        new->passenger=0;
                    }
                    else if(node->accident.user_type==2){
                        new->walker=0;
                        new->driver=0;
                        new->passenger=1;
                    }
                    else{
                        new->walker=1;
                        new->driver=0;
                        new->passenger=0;
                    }
                    if(node->accident.gender==1){
                        new->male=1;
                        new->female=0;
                    }
                    else{
                        new->male=0;
                        new->female=1;
                    }
                    new->next=p->next;
                    p->next=new;
                    return gen;
                }
            }
        }
    }
}
void crea_age_and_gen(Node* node, Age** id_age, Gen** id_gen){
    Age* age=*id_age;
    Gen* gen=*id_gen;
    if(node!=NULL){
        age=crea_age(node, age);
        gen=crea_gen(node, gen);
    }
}
Node* crea_node(Accident accident, Node* node){
    Node* new=malloc(sizeof(Node));
    new->accident.year=accident.year;
    new->accident.collision_id=accident.collision_id;
    new->accident.vehicle_id=accident.vehicle_id;
    new->accident.location=accident.location;
    new->accident.user_type=accident.user_type;
    new->accident.severity=accident.severity;
    new->accident.gender=accident.gender;
    new->accident.birth_year=accident.birth_year;
    new->accident.purpose=accident.purpose;
    new->next=node;
    return new;
}

void main(int argc, char **argv){
    Node* node=NULL;
    Age* age=NULL;
    Gen* gen=NULL;
    int age_gen=-1;
    int sort=-1;
    int type=-1;
    while(1){
        age_gen=main_ask(1);
        if(age_gen!=0){
            if(node==NULL){
                char* filename=NULL;
                strcpy(filename, argv[1]);
                FILE* file=fopen(filename, "r");
                if(file==NULL){
                    printf("\nErreur d'ouverture");
                    return;
                }
                char* line=malloc(sizeof(char)*40);
                char* vehicule_id=malloc(sizeof(char)*8);
                fgets(NULL, 256, file);
                Accident accident;
                while (fgets(line, sizeof(line), file) != NULL) {
                    for (int i = 0; line[i] != '\0'; i++) {
                        if (line[i] == ';') {
                            line[i] = ' ';
                        }
                    }
                    sscanf(line, "%d %d %s %d %d %d %d %d %d",&accident.year, &accident.collision_id, accident.vehicle_id, &accident.location, &accident.user_type, &accident.severity, &accident.gender, &accident.birth_year, &accident.purpose);
                    node=crea_node(accident, node);
                    crea_age_and_gen(node, &age, &gen);
                }
                fclose(file);
            }
            sort=main_ask(2);
            if(sort==1){
                type=main_ask(3);
            }
            else if(sort==2){
                type=main_ask(4);
            }
            if(sort!=0 && type!=0){
                if(age_gen==1){
                    pyramid(age, NULL, sort, type);
                }
                else{
                    pyramid(NULL, gen , sort, type);
                }
            }
        }
        else{
            if(node!=NULL){
                free_node(node);
                free_age(age);
                free_gen(gen);
            }
            return;
        }
    }
}
