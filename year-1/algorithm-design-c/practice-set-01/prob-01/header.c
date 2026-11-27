#include "header.h"

int *alocare(int n){
    int *v;
    v = calloc(n, sizeof(int));

    if(v == NULL){
        printf("Eroare la alocarea memoriei");
        exit(1);
    }
    
    return v;
}

void citire(int *v, int n){
    int i;
    for(i = 0; i < n; i++){
        printf("v[%d] = ", i);
        scanf("%d", &v[i]);
    }
}

void ordonare(int *v, int n){
    int i, j, aux;

    for(i = 0; i < n; i++){
        for(j = i+1; j < n; j++){
            if(v[i] > v[j]){
                aux = v[i];
                v[i] = v[j];
                v[j] = aux;
            }
        }
    }
}

void afisare(int *v, int n){
    int i;
    for(i = 0; i < n; i++){
        printf(" %d", v[i]);
    }
}