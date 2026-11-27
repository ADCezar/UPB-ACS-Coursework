#include "header.h"

Dequeue* createDequeue(){
    Dequeue *d;
    d = (Dequeue*)malloc(sizeof(Dequeue));
    

    if(d == NULL){
        return NULL;
    }

    d->santinela = (Node*)malloc(sizeof(Node));

    if(d->santinela == NULL){
        printf("Eroare la alocarea memoriei pt santinela.");
        exit(1);
    }
    d->santinela->url = NULL;
    d->santinela->next = d->santinela;
    d->santinela->prev = d->santinela;
    return d;
}

void push_front(Dequeue *d, Node *newNode){ 
    if((d->santinela)->next == d->santinela){
        newNode->prev = d->santinela;
        newNode->next = d->santinela;
        (d->santinela)->next = newNode;
        (d->santinela)->prev = newNode;
    }

    else{
        newNode->next = (d->santinela)->next;
        newNode->prev = d->santinela;
        (d->santinela)->next = newNode;
        (newNode->next)->prev = newNode;
    }
}

void pop_front(Dequeue *d){
    if((d->santinela)->next == d->santinela){
        return;
    }

    Node *aux = (d->santinela)->next;
    (d->santinela)->next = aux->next;
    (aux->next)->prev = d->santinela;

    free(aux->url);
    free(aux);
}

void push_rear(Dequeue *d, Node *newNode){
    if((d->santinela)->prev == d->santinela){
        newNode->prev = d->santinela;
        newNode->next = d->santinela;
        (d->santinela)->next = newNode;
        (d->santinela)->prev = newNode;
    }

    else{
        newNode->next = d->santinela;
        newNode->prev = (d->santinela)->prev;
        (d->santinela)->prev = newNode;
        (newNode->prev)->next = newNode;
    }
}

void pop_rear(Dequeue *d){
    if((d->santinela)->prev == d->santinela){
        return;
    }

    Node *aux = (d->santinela)->prev;
    (d->santinela)->prev = aux->prev;
    (aux->prev)->next = d->santinela;

    free(aux->url);
    free(aux);
}