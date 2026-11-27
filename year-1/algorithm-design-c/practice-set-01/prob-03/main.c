#include "header.h"

int main() {

    int n;
    printf("Introduceti numarul pentru calcularea factorialului: ");
    scanf("%d", &n);

    int fact;
    fact = factorial(n);
    printf("Factorialul numarului %d este %d.\n\n", n, fact);

    return 0;
}

