#include "header.h"

int main() {
    int n;
    printf("Introduceti numarul de elemente float din vector: ");
    scanf("%d", &n);

    float *v;
    alocare(&v, n);
    citire(v, n);
    quicksort(v, 0, n-1);

    int i;
    printf("\nVectorul ordonat este:\n");
    for(i = 0; i < n; i++){
        printf("%.2f ", v[i]);
    }

    return 0;
}

