#include "header.h"

Node *create(){
    int val;
    char c;

    Node* root = (Node*)malloc(sizeof(Node));
    if(root == NULL){
        printf("Eroare la alocarea memoriei");
        exit(1);
    }

    printf("Introduceti valoarea pentru nod: ");
    scanf(" %d", &val);

    root->val = val;

    printf("Nodul %d are subarbore stang? [d/n]: ", root->val);
    scanf(" %c", &c);

    if(c == 'd'){
        root->left = create();
    }

    else{
        root->left = NULL;
    }

    printf("Nodul %d are subarbore drept? [d/n]: ", root->val);
    scanf(" %c", &c);

    if(c == 'd'){
        root->right = create();
    }

    else{
        root->right = NULL;
    }

    return root;
}


void parcurgereSRD(Node *root){
    stackNode *s = NULL;

    while(1){
        while(root){
            push(&s, root);
            root = root->left;
        }

        if(isEmpty(s)){
            break;
        }

        root = pop(&s);
        printf("%d ", root->val);
        root = root->right;

    }

    deleteStack(&s);
}

void push(stackNode **top, Node *v){
    stackNode *newNode = (stackNode*)malloc(sizeof(stackNode));
    newNode->val = v;
    newNode->next = *top;
    *top = newNode;
}

int isEmpty(stackNode *top){
    return top == NULL;
}

Node* pop(stackNode** top){
    if(isEmpty(*top)){
        return NULL;
    }
    stackNode *temp = *top;
    Node* d = temp->val;
    *top = (*top)->next;
    free(temp);
    return d;
}

void deleteStack(stackNode **top){
    stackNode *topcopy = *top, *temp;
    while(topcopy != NULL){
        temp = topcopy;
        topcopy = topcopy->next;
        if(temp->val != NULL){
            printf("%d ", temp->val->val);
        }
        free(temp);
    }
    *top = NULL;
}

void postorder(Node *root){
    if(root){
        postorder(root->left);
        postorder(root->right);
        free(root);
    }
}
