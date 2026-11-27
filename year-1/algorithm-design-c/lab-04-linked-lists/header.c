#include "header.h"

void adaugare_nod(Node** head, int value, int color){
    Node *headcopy = *head;
    Node *newNode;

    while(headcopy->next != *head){
        headcopy = headcopy->next;
    }
    newNode = (Node*)malloc(sizeof(Node));
    newNode->value = value;
    newNode->color = color;
    newNode->next = *head;
    headcopy->next = newNode;
}


void afisare(Node *head){
    Node *headcopy = head;

    while(headcopy->next != head){
        headcopy = headcopy->next;
        printf("Numar: %d; Culoare: %d\n", headcopy->value, headcopy->color);
    }
}

void schimba(Node** head, int poz1, int poz2){
    if(head == NULL || *head == NULL || poz1 == poz2 || poz1 < 1 || poz2 < 1){
        return;
    }

    Node *sentinel = *head;
    Node *headcopy1 = sentinel, *headcopy2 = sentinel;
    Node *prec1, *act1, *urm1, *prec2, *act2, *urm2;
    int i = 0;

    while(headcopy1->next != sentinel && i < poz1 - 1){
        headcopy1 = headcopy1->next;
        i++;
    }
    if(headcopy1->next == sentinel){
        return;
    }
    prec1 = headcopy1;
    act1 = headcopy1->next;
    urm1 = act1->next;

    i = 0;
    while(headcopy2->next != sentinel && i < poz2 - 1){
        headcopy2 = headcopy2->next;
        i++;
    }
    if(headcopy2->next == sentinel){
        return;
    }
    prec2 = headcopy2;
    act2 = headcopy2->next;
    urm2 = act2->next;

    if(act1->next == act2){
        prec1->next = act2;
        act2->next = act1;
        act1->next = urm2;
    } else if(act2->next == act1){
        prec2->next = act1;
        act1->next = act2;
        act2->next = urm1;
    } else {
        prec1->next = act2;
        act2->next = urm1;
        prec2->next = act1;
        act1->next = urm2;
    }
}