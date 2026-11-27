#include <stdio.h>
#include <stdlib.h>

void alocare(float **v, int n);
void citire(float *v, int n);
void quicksort(float *v, int low, int high);
int partition(float *v, int low, int high);
void interschimba(float *a, float *b);