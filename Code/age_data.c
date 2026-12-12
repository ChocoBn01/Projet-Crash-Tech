#include "age_data.h"
#include "Biblio.h"
//Fonction affichant les generations
void aff_generation(int n){
    if(n==0){
        printf("%-36s", "Generation missionnaire [1860-1882]");
    }
    else if(n==1){
        printf("%-36s", "Generation perdue [1883-600]");
    }
    else if(n==2){
        printf("%-36s", "Generation grandiose [601-627]");
    }
    else if(n==3){
        printf("%-36s", "Generation silencieuse [628-645]");
    }
    else if(n==4){
        printf("%-36s", "Baby-Boomers [646-664]");
    }
    else if(n==5){
        printf("%-36s", "Generation X [665-680]");
    }
    else if(n==6){
        printf("%-36s", "Generation Y (Millenials)[681-696]");
    }
    else if(n==7){
        printf("%-36s", "Generation Z [697-2012]");
    }
    else if(n==8){
        printf("%-36s", "Generation Alpha [2013-2024]");
    }
    else{
        printf("%-36s", "Generation inconnue");
    }
}
//Fonction affichant les pyramides
void aff_type(Age* age, Gen* gen, int sort, int type, int max_walker, int max_driver, int max_passenger, int max_male, int max_female){
    double pct=0.0;
    int bars=0;
    int max=0;
    int count=0;
    if(gen==NULL){
        Age* p=age;
        printf("\n\n\nPiramides des ages en fonction ");
        if(sort==1){
            if(type==1 && max_walker!=0){
                max=max_walker;
                printf("du pourcentage de pietons :\n\n");
                while(p!=NULL){
                    count=p->walker;
                    pct=(100.0*count)/max;
                    bars=(int)(pct*15);
                    if(count>0 && bars==0){
                        bars=1;
                    }
                    if(bars>80){
                        bars=80;
                    }
                    if(count==0){
                        if(p->age==-1){
                            printf("%6d ???  | %6d ou   0.0 %%| :[", p->age, count);
                        }
                        else{
                            printf("%6d ans  | %6d ou   0.0 %%| :[", p->age, count);
                        }
                    }
                    else if(pct<1.0){
                        if(p->age==-1){
                            printf("%6d ???  | %6d ou   <1.0 %%| :[", p->age, count);
                        }
                        else{
                            printf("%6d ans  | %6d ou   <1.0 %%| :[", p->age, count);
                        }
                    }
                    else{
                        if(p->age==-1){
                            printf("%6d ???  | %6d ou %5.1f %%| :[", p->age, count, pct);
                        }
                        else{
                            printf("%6d ans  | %6d ou %5.1f %%| :[", p->age, count, pct);
                        }
                    }
                    for(int i=0; i<bars; i++){
                        printf("###");
                    }
                    printf("]\n");
                    p=p->next;
                }
            }
            else if(type==2 && max_driver!=0){
                max=max_driver;
                printf("du pourcentage de conducteurs :\n\n");
                while(p!=NULL){
                    count=p->driver;
                    pct=(100.0*count)/max;
                    bars=(int)(pct*15);
                    if(count>0 && bars==0){
                        bars=1;
                    }
                    if(bars>80){
                        bars=80;
                    }
                    if(count==0){
                        if(p->age==-1){
                            printf("%6d ???  | %6d ou   0.0 %%| :[", p->age, count);
                        }
                        else{
                            printf("%6d ans  | %6d ou   0.0 %%| :[", p->age, count);
                        }
                    }
                    else if(pct<1.0){
                        if(p->age==-1){
                            printf("%6d ???  | %6d ou   <1.0 %%| :[", p->age, count);
                        }
                        else{
                            printf("%6d ans  | %6d ou   <1.0 %%| :[", p->age, count);
                        }
                    }
                    else{
                        if(p->age==-1){
                            printf("%6d ???  | %6d ou %5.1f %%| :[", p->age, count, pct);
                        }
                        else{
                            printf("%6d ans  | %6d ou %5.1f %%| :[", p->age, count, pct);
                        }
                    }
                    for(int i=0; i<bars; i++){
                        printf("###");
                    }
                    printf("]\n");
                    p=p->next;
                }
            }
            else if(max_passenger!=0){
                max=max_passenger;
                printf("du pourcentage de passagers :\n\n");
                while(p!=NULL){
                    count=p->passenger;
                    pct=(100.0*count)/max;
                    bars=(int)(pct*15);
                    if(count>0 && bars==0){
                        bars=1;
                    }
                    if(bars>80){
                        bars=80;
                    }
                    if(count==0){
                        if(p->age==-1){
                            printf("%6d ???  | %6d ou   0.0 %%| :[", p->age, count);
                        }
                        else{
                            printf("%6d ans  | %6d ou   0.0 %%| :[", p->age, count);
                        }
                    }
                    else if(pct<1.0){
                        if(p->age==-1){
                            printf("%6d ???  | %6d ou   <1.0 %%| :[", p->age, count);
                        }
                        else{
                            printf("%6d ans  | %6d ou   <1.0 %%| :[", p->age, count);
                        }
                    }
                    else{
                        if(p->age==-1){
                            printf("%6d ???  | %6d ou %5.1f %%| :[", p->age, count, pct);
                        }
                        else{
                            printf("%6d ans  | %6d ou %5.1f %%| :[", p->age, count, pct);
                        }
                    }
                    for(int i=0; i<bars; i++){
                        printf("###");
                    }
                    printf("]\n");
                    p=p->next;
                }
            }
        }
        else{
            if(type==1 && max_male!=0){
                max=max_male;
                printf("du pourcentage d'homme :\n\n");
                while(p!=NULL){
                    count=p->male;
                    pct=(100.0*count)/max;
                    bars=(int)(pct*15);
                    if(count>0 && bars==0){
                        bars=1;
                    }
                    if(bars>80){
                        bars=80;
                    }
                    if(count==0){
                        if(p->age==-1){
                            printf("%6d ???  | %6d ou   0.0 %%| :[", p->age, count);
                        }
                        else{
                            printf("%6d ans  | %6d ou   0.0 %%| :[", p->age, count);
                        }
                    }
                    else if(pct<1.0){
                        if(p->age==-1){
                            printf("%6d ???  | %6d ou   <1.0 %%| :[", p->age, count);
                        }
                        else{
                            printf("%6d ans  | %6d ou   <1.0 %%| :[", p->age, count);
                        }
                    }
                    else{
                        if(p->age==-1){
                            printf("%6d ???  | %6d ou %5.1f %%| :[", p->age, count, pct);
                        }
                        else{
                            printf("%6d ans  | %6d ou %5.1f %%| :[", p->age, count, pct);
                        }
                    }
                    for(int i=0; i<bars; i++){
                        printf("###");
                    }
                    printf("]\n");
                    p=p->next;
                }
            }
            else if(max_female!=0){
                max=max_female;
                printf("du pourcentage de femmes :\n\n");
                while(p!=NULL){
                    count=p->female;
                    pct=(100.0*count)/max;
                    bars=(int)(pct*15);
                    if(count>0 && bars==0){
                        bars=1;
                    }
                    if(bars>80){
                        bars=80;
                    }
                    if(count==0){
                        if(p->age==-1){
                            printf("%6d ???  | %6d ou   0.0 %%| :[", p->age, count);
                        }
                        else{
                            printf("%6d ans  | %6d ou   0.0 %%| :[", p->age, count);
                        }
                    }
                    else if(pct<1.0){
                        if(p->age==-1){
                            printf("%6d ???  | %6d ou   <1.0 %%| :[", p->age, count);
                        }
                        else{
                            printf("%6d ans  | %6d ou   <1.0 %%| :[", p->age, count);
                        }
                    }
                    else{
                        if(p->age==-1){
                            printf("%6d ???  | %6d ou %5.1f %%| :[", p->age, count, pct);
                        }
                        else{
                            printf("%6d ans  | %6d ou %5.1f %%| :[", p->age, count, pct);
                        }
                    }
                    for(int i=0; i<bars; i++){
                        printf("###");
                    }
                    printf("]\n");
                    p=p->next;
                }
            }
        }
    }
    else{
        Gen* p=gen;
        printf("\n\n\nPyramides des ages en fonction ");
        if(sort==1){
            if(type==1 && max_walker!=0){
                max=max_walker;
                printf("du pourcentage de pietons :\n\n");
                while(p!=NULL){
                    count=p->walker;
                    pct=(100.0*count)/max;
                    bars=(int)pct;
                    if(count>0 && bars==0){
                        bars=1;
                    }
                    aff_generation(p->gen);
                    if(count==0){
                        printf(" | %6d ou   0.0 %%| :[", count);
                    }
                    else if(pct<1.0){
                        printf(" | %6d ou  <1.0 %%| :[", count);
                    }
                    else{
                        printf(" | %6d ou %5.1f %%| :[", count, pct);
                    }
                    for(int i=0; i<bars; i++){
                        printf("###");
                    }
                    printf("]\n");
                    p=p->next;
                }
            }
            else if(type==2 && max_driver!=0){
                max=max_driver;
                printf("du pourcentage de conducteurs :\n\n");
                while(p!=NULL){
                    count=p->driver;
                    pct=(100.0*count)/max;
                    bars=(int)pct;
                    if(count>0 && bars==0){
                        bars=1;
                    }
                    aff_generation(p->gen);
                    if(count==0){
                        printf(" | %6d ou   0.0 %%| :[", count);
                    }
                    else if(pct<1.0){
                        printf(" | %6d ou  <1.0 %%| :[", count);
                    }
                    else{
                        printf(" | %6d ou %5.1f %%| :[", count, pct);
                    }
                    for(int i=0; i<bars; i++){
                        printf("###");
                    }
                    printf("]\n");
                    p=p->next;
                }
            }
            else if(max_passenger!=0){
                max=max_passenger;
                printf("du pourcentage de passagers :\n\n");
                while(p!=NULL){
                    count=p->passenger;
                    pct=(100.0*count)/max;
                    bars=(int)pct;
                    if(count>0 && bars==0){
                        bars=1;
                    }
                    aff_generation(p->gen);
                    if(count==0){
                        printf(" | %6d ou   0.0 %%| :[", count);
                    }
                    else if(pct<1.0){
                        printf(" | %6d ou  <1.0 %%| :[", count);
                    }
                    else{
                        printf(" | %6d ou %5.1f %%| :[", count, pct);
                    }
                    for(int i=0; i<bars; i++){
                        printf("###");
                    }
                    printf("]\n");
                    p=p->next;
                }
            }
        }
        else{
            if(type==1 && max_male!=0){
                max=max_male;
                printf("du pourcentage d'homme :\n\n");
                while(p!=NULL){
                    count=p->male;
                    pct=(100.0*count)/max;
                    bars=(int)pct;
                    if(count>0 && bars==0){
                        bars=1;
                    }
                    aff_generation(p->gen);
                    if(count==0){
                        printf(" | %6d ou   0.0 %%| :[", count);
                    }
                    else if(pct<1.0){
                        printf(" | %6d ou  <1.0 %%| :[", count);
                    }
                    else{
                        printf(" | %6d ou %5.1f %%| :[", count, pct);
                    }
                    for(int i=0; i<bars; i++){
                        printf("###");
                    }
                    printf("]\n");
                    p=p->next;
                }
            }
            else if(max_female!=0){
                max=max_female;
                printf("du pourcentage de femmes :\n\n");
                while(p!=NULL){
                    count=p->female;
                    pct=(100.0*count)/max;
                    bars=(int)pct;
                    if(count>0 && bars==0){
                        bars=1;
                    }
                    aff_generation(p->gen);
                    if(count==0){
                        printf(" | %6d ou   0.0 %%| :[", count);
                    }
                    else if(pct<1.0){
                        printf(" | %6d ou  <1.0 %%| :[", count);
                    }
                    else{
                        printf(" | %6d ou %5.1f %%| :[", count, pct);
                    }
                    for(int i=0; i<bars; i++){
                        printf("###");
                    }
                    printf("]\n");
                    p=p->next;
                }
            }
        }
    }
}
//Fonction creant les valeurs maximales pour les pourcentages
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
//Fonction centralisant les questions utilisateurs de age data
int main_ask(int ask){
    int verif=0;
    int ans=-1;
    if(ask==1){
        while(verif==0){
            printf("\n\n\nDe quel maniere voulez vous trier les donnees :\n          -En fonction de l'age  [tapez 1]\n          -En fonction de la generation  [tapez 2]\n          -Quitter [tapez 0]\n");
            ans=get_int();
            if(ans==0||ans==1||ans==2){
                verif=1;
            }
        }
    }
    else if(ask==2){
        while(verif==0){
            printf("\n\n\nQue voulez vous analyser :\n          -Statistique en fonction du type de personne(pieton, passager ou conduteur)  [tapez 1]\n          -Statistique en fonction du genre  [tapez 2]\n          -Quitter [tapez 0]\n");
            ans=get_int();
            if(ans==0||ans==1||ans==2){
                verif=1;
            }
        }
    }
    else if(ask==3){
        while(verif==0){
            printf("\n\nDe quel type de personne voulez vous les infos :\n          -Les pietons  [tapez 1]\n          -Les conducteurs  [tapez 2]\n          -Les passagers  [tapez 3]\n          -Quitter  [tapez 0]\n");
            ans=get_int();
            if(ans==1||ans==2||ans==3||ans==0){
                verif=1;
            }
        }
    }
    else{
        while(verif==0){
            printf("\n\nDe quel sexe voulez vous les infos :\n          -Les hommes  [tapez 1]\n          -Les femmes  [tapez 2]\n          -Quitter  [tapez 0]\n");
            ans=get_int();
            if(ans==1||ans==2||ans==0){
                verif=1;
            }
        }
    }
    return ans;
}
//Fonctions de liberation memoire
void free_node(Node* node){
    if(node==NULL){
        return;
    }
    while(node!=NULL){
        Node* temp=node;
        node=node->next;
        free(temp);
    }
}
void free_age(Age* age){
    if(age==NULL){
        return;
    }
    while(age!=NULL){
        Age* temp=age;
        age=age->next;
        free(temp);
    }
}
void free_gen(Gen* gen){
    if(gen==NULL){
        return;
    }
    while(gen!=NULL){
        Gen* temp=gen;
        gen=gen->next;
        free(temp);
    }
}
//Fonction permettant de donner la valeur de la generation selon l'age
int class_gen(int val){
    if(val >= 1860 && val <= 1882){
        return 0;
    }
    else if(val >= 1883 && val <= 600){
        return 1;
    }
    else if(val >= 601 && val <= 627){
        return 2;
    }
    else if(val >= 628 && val <= 645){
        return 3;
    }
    else if(val >= 646 && val <= 664){
        return 4;
    }
    else if(val >= 665 && val <= 680){
        return 5;
    }
    else if(val >= 681 && val <= 696){
        return 6;
    }
    else if(val >= 697 && val <= 2012){
        return 7;
    }
    else if(val >= 2013 && val <= 2024){
        return 8;
    }
    return -1;
}
//Fonction creant toutes la liste chainee de l'age
Age* crea_age(Node* node, Age* age){
    if(age==NULL){
        Age* new=malloc(sizeof(Age));
        if(new==NULL){
            return age;
        }
        new->age=2024-node->accident.birth_year;
        if(new->age>=130){
            new->age=-1;
        }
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
        if(age_val>=130){
            age_val=-1;
        }
        if(age_val<p->age){
            Age* new=malloc(sizeof(Age));
            if(new==NULL){
                return age;
            }
            new->age=2024-node->accident.birth_year;
            if(new->age>=130){
                new->age=-1;
            }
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
                    if(new==NULL){
                        return age;
                    }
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
                p=p->next;
            }
        }
    }
    return age;
}
//Fonction creant toutes la liste chainee des generations
Gen* crea_gen(Node* node, Gen* gen){
    if(gen==NULL){
        Gen* new=malloc(sizeof(Gen));
        if(new==NULL){
            return gen;
        }
        new->gen=class_gen(node->accident.birth_year);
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
        int gen_val=class_gen(node->accident.birth_year);
        if(gen_val<p->gen){
            Gen* new=malloc(sizeof(Gen));
            if(new==NULL){
                return gen;
            }
            new->gen=class_gen(node->accident.birth_year);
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
                    if(new==NULL){
                        return gen;
                    }
                    new->gen=class_gen(node->accident.birth_year);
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
                p=p->next;
            }
        }
    }
    return gen;
}
//Fonction creant les listes chainees
void crea_age_and_gen(Node* node, Age** id_age, Gen** id_gen){
    if(node!=NULL){
        *id_age=crea_age(node, *id_age);
        *id_gen=crea_gen(node, *id_gen);
    }
}
//Fonction creant la liste chainee des personnes
Node* crea_node(Accident accident, Node* node){
    Node* new=malloc(sizeof(Node));
    if(new==NULL){
        return node;
    }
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
//main
void menu_age_data(char* filename) {
    Node* node = NULL;
    Age* age = NULL;
    Gen* gen = NULL;
    int age_gen = -1;
    int sort = -1;
    int type = -1;

    while (1) {
        age_gen = main_ask(1);
        if (age_gen != 0) {
            if (node == NULL) {
                FILE* file = fopen(filename, "r");
                if (file == NULL) {
                    printf("\nErreur d'ouverture\n");
                    exit(1);
                }
                char* line = malloc(sizeof(char) * 256);
                if (line == NULL) {
                    fclose(file);
                    exit(1);
                }
                if (fgets(line, 256, file) == NULL) {
                    free(line);
                    fclose(file);
                    exit(1);
                }
                Accident accident;
                accident.vehicle_id = malloc(sizeof(char) * 8);
                if (accident.vehicle_id == NULL) {
                    free(line);
                    fclose(file);
                    exit(1);
                }
                while (fgets(line, 256, file) != NULL) {
                    for (int i = 0; line[i] != '\0'; i++) {
                        if (line[i] == ';') {
                            line[i] = ' ';
                        }
                    }
                    if (sscanf(line, "%d %d %7s %d %d %d %d %d %d", &accident.year, &accident.collision_id, accident.vehicle_id, &accident.location, &accident.user_type, &accident.severity, &accident.gender, &accident.birth_year, &accident.purpose) == 9) {
                        node = crea_node(accident, node);
                        crea_age_and_gen(node, &age, &gen);
                    }
                }
                free(accident.vehicle_id);
                free(line);
                fclose(file);
            }
            sort = main_ask(2);
            if (sort == 1) {
                type = main_ask(3);
            } else if (sort == 2) {
                type = main_ask(4);
            }
            if (sort != 0 && type != 0) {
                if (age_gen == 1) {
                    pyramid(age, NULL, sort, type);
                } else {
                    pyramid(NULL, gen, sort, type);
                }
            }
        } else {
            if (node != NULL) {
                free_node(node);
                free_age(age);
                free_gen(gen);
            }
            return;
        }
    }
}
