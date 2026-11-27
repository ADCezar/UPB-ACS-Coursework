#include "header.h"

int main() {
    
    Node *head;
    head = NULL;
    head = (Node*)malloc(sizeof(Node));
    head->next = head;


    int value[13] = {2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14};
    int color[4] = {0, 1, 2, 3};

    int i, j;

    for(i = 0; i < 13; i++){
        for(j = 0; j < 4; j++){
            adaugare_nod(&head, value[i], color[j]);
        }
    }

    afisare(head);

    int poz1, poz2;

    printf("Introduceti pozitiile pe care doriti sa le schimbati: ");
    scanf("%d%d", &poz1, &poz2);

    schimba(&head, poz1, poz2);

    Node *curr = head->next;
    while(curr != head){
        Node *tmp = curr;
        curr = curr->next;
        free(tmp);
    }
    free(head);

    return 0;
}