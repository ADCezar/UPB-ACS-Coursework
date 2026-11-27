#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int *generare(int dim, int k, int d);
void afisare_g(int *v, int dim);
int *histograma(int *v, int dim, int k);
int *histograma_bin(int *h, int bin, int k);