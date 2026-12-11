#include "Biblio.h"
int get_int(){
    int value=0;
    if(scanf("%d", &value)==1){
        return value;
    }
    else{
        int c;
        while ((c = getchar()) != '\n' && c != EOF){
        }
        return -1;
    }
}
long get_long(){
    long value=0;
    if(scanf("%ld", &value)==1){
        return value;
    }
    else{
        int c;
        while ((c = getchar()) != '\n' && c != EOF){
        }
        return -1;
    }
}
