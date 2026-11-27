#include "header.h"

int main(){

    Masina m;
    citire(&m);
    afisare(&m);
    free(m.marca);

    return 0;
}

