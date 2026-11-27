#include "header.h"

int main(){
    
    Dequeue *d;
    d = createDequeue();

    if(d == NULL){
        printf("Eroare la alocarea memoriei pentru dequeue.");
        exit(1);
    }

    int n;
    char url[256];
    
    printf("Introduceti numarul de url-uri:");
    scanf("%d", &n);
    getchar();


    int i;
    for(i = 0; i < n; i++){
        printf("url %d: ", i+1);
        if(fgets(url, sizeof(url), stdin) == NULL){
            break;
        }
        size_t len = strlen(url);
        if(len > 0 && url[len - 1] == '\n'){
            url[--len] = '\0';
        }
        Node *node = (Node*)malloc(sizeof(Node));
        if(node == NULL){
            printf("Eroare la alocarea memoriei pentru nod.");
            exit(1);
        }
        node->url = (char*)malloc(len + 1);
        if(node->url == NULL){
            printf("Eroare la alocarea memoriei pentru url.");
            exit(1);
        }
        strcpy(node->url, url);
        push_rear(d, node);
    }

    while(d->santinela->next != d->santinela){
        pop_front(d);
    }
    free(d->santinela);
    free(d);

    return 0;
}