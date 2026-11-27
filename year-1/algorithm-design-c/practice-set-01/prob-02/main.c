#include "header.h"

int main() {
    int l, c;
    printf("Introduceti numarul de linii: ");
    scanf("%d", &l);
    printf("Introduceti numarul de coloane: ");
    scanf("%d", &c);

    int **m;
    m = aloca(l, c);
    citire(m, l, c);
    printf("Matricea introdusa:\n");
    afisare(m, l, c);

    int **p;
    p = patrat(m, l, c);
    if (p != NULL){
        printf("\nMatricea la patrat:\n");
        afisare(p, l, c);
    }

    diagonala(m, l, c);
    
    printf("\n\n");
    return 0;
}

