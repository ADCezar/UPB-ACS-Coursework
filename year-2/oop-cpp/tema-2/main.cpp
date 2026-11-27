#include "ferma.h"
#include <iostream>

/*
    Functia main:
    1. Valideaza argumentele din linia de comanda.
    2. Aloca obiectul principal 'Ferma' pe HEAP pentru a preveni Stack Overflow.
    3. Deleaga logica de incarcare si simulare catre obiectul 'ferma'.
    4. Elibereaza memoria la final.
*/
int main(int argc, char* argv[]) {
    // 1. Validare argumente
    if (argc < 3) {
        std::cerr << "Utilizare: ./ferma intrare.txt iesire.out\n";
        return 1;
    }

    std::string fisierIntrare = argv[1];
    std::string fisierIesire = argv[2];

    // 2. Alocam 'ferma' pe heap folosind 'new'
    // Acest lucru este critic pentru a preveni Stack Overflow,
    // deoarece obiectul Ferma contine array-uri statice mari.
    Ferma* ferma = new Ferma();

    // 3. Delegare logica
    if (!ferma->incarcaDinFisier(fisierIntrare)) {
        delete ferma; // Eliberam memoria daca incarcarea esueaza
        return 1;
    }

    ferma->simuleaza(fisierIesire);

    // 4. Eliberam memoria
    delete ferma;

    return 0;
}