#include <stdio.h>
#include <stdlib.h>

struct n{
    int val;
    struct n *right, *left; 
};

typedef struct n Node;

struct elem{
    Node *val;
    struct elem *next;
};

typedef struct elem stackNode;


Node *create();
void parcurgereSRD(Node *root);
void push(stackNode **top, Node *v);
Node* pop(stackNode** top);
int isEmpty(stackNode *top);
void deleteStack(stackNode **top);
void postorder(Node *root);