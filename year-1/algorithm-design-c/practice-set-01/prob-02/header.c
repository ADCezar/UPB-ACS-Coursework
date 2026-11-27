#include "header.h"

int **aloca(int l, int c){
    int **m;
    int i;

    m = calloc(l, sizeof(int*));
    if(m == NULL){
        printf("Eroare la alocarea memoriei pentru vectorii de linie.");
        exit(1);
    }
    for(i = 0; i<l; i++){
        m[i] = calloc(c, sizeof(int));
        
        if(m[i] == NULL){
            printf("Eroare la alocarea memoriei pentru elementele vectorului %d.", i);
            exit(1);
        }
    }
    return m;
}

void citire(int **m, int l, int c){
    int i, j;
    for(i = 0; i < l; i++){
        for(j = i; j < c; j++){
            printf("m[%d][%d] = ", i, j);
            scanf("%d", &m[i][j]);
        }
    }
}

void afisare(int **m, int l, int c){
    int i, j;
    for(i = 0; i < l; i++){
        for(j = 0; j < c; j++){
            printf("%d ", m[i][j]);
        }
        printf("\n");
    }
}

int **patrat(int **m, int l, int c){
    int **p;
    int i, j, k;

    if(l != c){
        printf("Matricea nu este patratica, deci nu se poate calcula patratul.");
        return NULL;
    }

    p = calloc(l, sizeof(int*));
    if(p == NULL){
        printf("Eroare la acolarea memoriei pentru vectorii de linie pentru matricea patratica.");
        return p;
    }
    for(i = 0; i < l; i++){
        p[i] = calloc(c, sizeof(int));
        if(p[i] == NULL){
            printf("Eroare la alocarea memoriei pentru elementele vectorului %d.", i);
            return NULL;
        }
    }

    for(i = 0; i < l; i++){
        for(j = 0; j < c; j++){
            for(k = 0; k < c; k++){
                p[i][j] += m[i][k] * m[k][j];
            }
        }
    }

    return p;
}

void diagonala(int **m, int l, int c){
    if(l != c){
        printf("\nMatricea nu are diagonala principala deoarece nu este patratica.");
        return;
    }
    int i, j;
    int suma = 0;
    for(i = 0; i < l;i++){
        for(j = 0; j < c; j++){
            if(i == j){
                suma += m[i][j];
            }
        }
    }
    printf("\nSuma elementelor de pe diagonala pricipala a matricei introduse este: %d", suma);
}

