#include "header.h"

int main() {
    int n;
    printf("Introduceti numarul de elemente din vector: ");
    scanf("%d", &n);

    int *v;
    v = alocare(n);

    citire(v, n);

    int i;
    printf("\nNeordonat: ");
    afisare(v, n);

    ordonare(v, n);
    printf("\nOrdonat crescator: ");
    afisare(v, n);


    printf("\n\n");
    return 0;
}

