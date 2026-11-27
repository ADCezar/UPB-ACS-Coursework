#include <stdio.h>
#include <stdlib.h>
#include <string.h>


typedef struct {
    char *marca;
    int pret;
    char numar[8];
} Masina;

void citire(Masina *m);
Masina* alocarevector(int n);
void afisare(const Masina *m);
void afisare_vector(const Masina *v, int n);
void setare_marca(Masina *m, const char *marca_noua);
