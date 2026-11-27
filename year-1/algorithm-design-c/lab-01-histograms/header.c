#include "header.h"

int *generare(int dim, int k, int d){
    int *v;
    double x;

    v = (int*)malloc(dim * sizeof(int));
    if(v == NULL){
        printf("Eroare la alocarea memoriei pentru vector");
        exit(1);
    }

    int nr;
    nr = dim * d / 100;
    printf("Numarul maxim de elemente diferite de 0 este: %d.\n", nr);

    int i, aux = 0;

    srand(time(NULL));
    for(i = 0; i < dim; i++){
        
        x = rand();

        v[i] = 2 * k * (x / RAND_MAX) - k + 1; //am adaugat 1 caci nu imi genera valori in capetele intervalului

        if(v[i] != 0){
            aux++;
            if(aux > nr){
                i--;
                aux--;
            }
        }
    }

    return v;
}

void afisare_g(int *v, int dim){

    printf("Vectorul generat este:");

    int i;
    for(i = 0; i < dim; i++){
        printf(" %d", v[i]);
    }
    printf("\n");
}

int *histograma(int *v, int dim, int k){

    int *h;
    h = (int*)malloc((2 * k + 1) * sizeof(int));
    if(h == NULL){
        printf("Eroare la alocarea memoriei pt histograma.");
        exit(1);
    }

    int i, j;
    int aux = 0;
    for(i = -k; i <= k; i++){
        for(j = 0; j < dim; j++){
            if(v[j] == i){
                aux++;
            }
        }
        
        h[i+k] = aux;
        aux = 0;
    }

    return h;
}


int *histograma_bin(int *h, int bin, int k){
    if(bin <= 0) return NULL;
    int *hb;
    hb = (int*)malloc(bin * sizeof(int));
    if(hb == NULL){
        printf("Eroare la alocarea memoriei pt histograma pe bin-uri.");
        exit(1);
    }

    int intrvl = (2*k + 1) / bin;
    int i, j, u = 0, aux = 0;

    for(i = 0; i < 2*k+1 && u < bin;){
        for(j = 0; j < intrvl && i < 2*k+1; j++){
            aux += h[i];
            i++;
        }
        hb[u] = aux;
        u++;
        aux = 0;
    }

    return hb;
}
