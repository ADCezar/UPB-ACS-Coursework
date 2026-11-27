#include "header.h"

void alocare(float **v, int n){
    *v = malloc(n * sizeof(float));
    if(*v == NULL){
        printf("Eroare la alocarea memoriei.");
        exit(1);
    }
    printf("Alocare reusita!");
}

void citire(float *v, int n){
    int i;
    printf("\nIntroduceti elementele din vector:\n");
    for(i = 0; i < n; i++){
        printf("v[%d] = ", i);
        scanf("%f", &v[i]);
    }
}

void quicksort(float *v, int low, int high){
    if(low < high){
        int q = partition(v, low, high);
        quicksort(v, low, q-1);
        quicksort(v, q+1, high);
    }
}

int partition(float *v, int low, int high){
    int pivot;
    int middle = (low + high) / 2;
    float aux;

    if(v[middle] > v[low] && v[middle] < v[high]){
        interschimba(&v[middle], &v[high]);
    }
    else if(v[low] > v[middle] && v[low] < v[high]){
        interschimba(&v[low], &v[high]);
    }

    pivot = v[high];

    int i, j;
    i = low -1;
    for(j = low; j <= high - 1; j++){
        if(v[j] > pivot){
            i++;
            interschimba(&v[i], &v[j]);
        }
    }
    interschimba(&v[i+1], &v[high]);

    return (i+1);
}

void interschimba(float *a, float *b){
    float aux;
    aux = *a;
    *a = *b;
    *b = aux;
}