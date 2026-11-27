#include "functions.h"

int main(int argc, char *argv[]){
    if(argc < 3){
        cerr << "Utilizare: ./tema1 intrare.txt iesire.txt\n";
        return 1;
    }

    int n, k;
    student *studenti = nullptr;

    citireDate(studenti, n, k, argv[1], argv[2]);

    if(n == 0 || k == 0){
        return 0;
    }

    calculatorMedie(studenti, n, k);

    sortare(studenti, n);

    scriereDate(studenti, k, argv[2]);

    eliberareMemorie(studenti, n);

    return 0;
}