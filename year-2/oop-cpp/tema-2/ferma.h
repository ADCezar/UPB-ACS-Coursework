// ferma.h
#ifndef FERMA_H
#define FERMA_H

#include <fstream>
#include <string>
#include "leguma.h"
#include "patrat.h"

/*  Clasa centrala care gestioneaza toata logica simularii.
    Contine starea fermei (patratele, legumele disponibile, banii)
    si metodele pentru incarcarea datelor, rularea simularii
    si calcularea strategiei optime.
*/
class Ferma {
private:
    static const int MAX_L = 100;
    static const int MAX_LEGUME = 20;

    int dimensiune;
    int numarZile;
    int baniInitiali;
    int baniCurenti;
    int numarLegume;
    double costMediuLegume; 

    Leguma legume[MAX_LEGUME];
    Patrat patrate[MAX_L][MAX_L];


    // Gaseste indexul unei legume pe baza numelui sau.
    int gasesteIndiceLegumaDupaNume(const std::string& nume) const;

    // Scrie coordonata unui patrat in formatul cerut 
    void scrieCoordonata(std::ofstream& iesire, int linie, int coloana) const;

    /*
        Ruleaza validarile (bani, timp, rotatie) si aplica bonusurile
        si penalizarile "tuned" pentru a alege cea mai buna leguma
        pentru un patrat specific, la o zi specifica.
    */
    double alegeLegumaPentruPatrat(const Patrat& patrat, int ziCurenta, int& indiceAleasa) const;

    /*  Calculeaza scorul potential pe termen lung
        pentru fiecare tip de leguma, folosind o metoda de estimare
        recursiva a celor mai bune lanturi de rotatie.
    */
    void calculeazaScorPotential();

public:
    // Constructor pentru clasa Ferma. Initializeaza valorile default.
    Ferma();

    // Citeste datele din fisierul de intrare si initializeaza starea fermei.
    bool incarcaDinFisier(const std::string& fisierIntrare);

    // Ruleaza simularea principala zi de zi.
    void simuleaza(const std::string& fisierIesire);
};

#endif