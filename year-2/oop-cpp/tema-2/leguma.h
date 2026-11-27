#ifndef LEGUMA_H
#define LEGUMA_H

#include <string>

// Stocheaza datele pentru un tip de leguma (cost, pret, timp) si regulile de rotatie specifice ei.

class Leguma {
private:
    std::string nume;
    int timpCultivare;
    int costPlantare;
    int pretVanzare;
    int index; // Indexul propriu in array-ul 'legume' al fermei
    
    // Scorul de profit pe termen lung, calculat de Ferma
    double scorPotential; 

    // Date pentru rotatie
    bool poateDupaOrice; // Flag N/A
    static const int MAX_DUPA = 20;
    int permiseDupa[MAX_DUPA]; // Array de indexuri de legume dupa care poate fi plantata
    int numarPermiseDupa;

public:
    // Constructor. Initializeaza datele la 0 sau string gol.
    Leguma();

    // Seteaza datele principale ale legumei.
    void seteazaDate(const std::string& n, int timp, int cost, int pret, int idx);

    // Gettere simple
    const std::string& obtineNume() const;
    int obtineTimpCultivare() const;
    int obtineCostPlantare() const;
    int obtinePretVanzare() const;
    int obtineIndex() const;

    // Gettere/Settere pentru Scorul Potential
    double obtineScorPotential() const;
    void seteazaScorPotential(double scor);

    // Functii pentru Rotatie
    
    // Reseteaza regulile de rotatie (folosit la incarcare).
    void resetareRotatie();

    // Seteaza flag-ul N/A (poate fi plantata dupa orice).
    void seteazaPoateDupaOrice(bool valoare);
    bool obtinePoateDupaOrice() const;

    // Adauga un index de leguma in lista de permisiuni.
    void adaugaPermisDupa(int indiceLeguma);

    // Verifica daca aceasta leguma poate fi plantata dupa o alta leguma.

    bool poateFiPlantataDupa(int indiceLegumaAnterioara) const;
};

#endif