#include "header.h"

int main() {
    
    int dim, k, d;

    printf("Introduceti valorile dim, k, d (separate prin spatiu):");
    scanf("%d %d %d", &dim, &k, &d);

    

    int *v, *h;

    v = generare(dim, k, d);
    afisare_g(v, dim);
    h = histograma(v, dim, k);

    int i, j;
    for(i = -k; i <= k; i++){
        printf("Valoarea %d apare de %d ori.\n", i, h[i+k]);
    }

    int bin;
    printf("Va recomand sa alegeti una din urmatoarele valori pentru numarul de bin-uri:");

    for(i = 2; i <(2*k+1)/2; i++){
        if((2*k+1)%i == 0){
            printf(" %d", i);
        }
    }

    printf("\nIntroduceti numarul de bin-uri: ");
    scanf("%d", &bin);
    int *hb;
    hb = histograma_bin(h, bin, k);
    
    j = 0;
    for(i = -k; i <= k; i++){
        printf("In intervalul [%d;%d] se afla %d numere.\n", i, i + ((2*k + 1) / bin) - 1, hb[j]);
        i = i + ((2*k + 1) / bin) - 1;
        j++;
    }
    
    free(v);
    free(h);
    free(hb);
    v = NULL;
    h = NULL;
    hb = NULL;

    printf("\n\n");
    return 0;
}

