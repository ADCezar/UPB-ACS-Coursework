#include "header.h"

int main() {
    Node *root = create();

    parcurgereSRD(root);
    postorder(root);

    return 0;
}