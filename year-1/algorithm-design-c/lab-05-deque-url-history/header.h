#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Elem{
    char *url;
    struct Elem *next, *prev;
} Node;

typedef struct{
    Node *santinela;
    
} Dequeue;

Dequeue* createDequeue();
void push_front(Dequeue *d, Node *newNode);
void pop_front(Dequeue *d);
void push_rear(Dequeue *d, Node *newNode);
void pop_rear(Dequeue *d);