#include "header.h"
void citire(Masina *m){
    char aux[100];

    printf("Introduceti marca masinii: ");
    scanf("%99s", aux);

    m->marca = (char*)malloc(strlen(aux) + 1);
    if(m->marca == NULL){
        printf("Eroare la alocarea memoriei pentru marca.");
        exit(1);
    }
    strcpy(m->marca, aux);
    printf("Ati introdus marca %s\n", aux);

    printf("Introduceti pretul masinii: ");
    scanf("%d", &m->pret);
    printf("Introduceti numarul masinii: ");
    scanf("%7s", m->numar);
}

Masina* alocarevector(int n){
    Masina* vector;
    vector = (Masina*) calloc(n, sizeof(Masina));

    if(vector == NULL){
        printf("Eroare la alocarea memoriei pentru vectorul de masini");
        exit(1);
    }
    int i;
    for(i = 0; i < n; i++){
        citire(&vector[i]);
    }
    return vector;
}

void afisare(const Masina *m) {
    printf("Marca: %s, Pret: %d, Numar: %s\n", m->marca, m->pret, m->numar);
}

void afisare_vector(const Masina* v, int n){
    int i;
    for(i = 0; i < n; i++){
        afisare(&v[i]);
    }
}

void setare_marca(Masina* m, const char *marca_noua){
    free(m->marca);
    m->marca = (char*)malloc(strlen(marca_noua) + 1);
    if(m->marca == NULL){
        printf("Eroare la alocarea memoriei pentru marca.");
        exit(1);
    }
    strcpy(m->marca, marca_noua);
}
