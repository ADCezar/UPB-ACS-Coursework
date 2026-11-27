#include "header.h"

void afisare(){
    int *v, *temp;
    int i = 0;
    v = calloc(1, sizeof(int));
    if(v == NULL){
        printf("Eroare la alocarea memoriei.");
        exit(1);
    }

    printf("v[%d] = ", i);
    scanf("%d", &v[i]);

    while(v[i] != -1){
        i++;
        temp = realloc(v, (i+1) * sizeof(int));
        if(temp == NULL){
            printf("Eroare la alocarea memoriei.");
            exit(1);
        }
        v = temp;
        printf("v[%d] = ", i);
        scanf("%d", &v[i]);
    }

    printf("Numerele introduse in ordine inversa:");
    while(i >= 0){
        printf(" %d", v[i]);
        i--;
    }
}