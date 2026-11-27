#include <stdio.h>
#include <stdlib.h>

struct card{
    int value; //valori 2-14
    int color; //valori 0-3
    struct card* next;
};

typedef struct card Node;
void adaugare_nod(Node** head, int value, int color);
void afisare(Node *head);
void schimba(Node** head, int poz1, int poz2);


