#ifndef PATRAT_H
#define PATRAT_H

/*  Reprezinta o singura celula (un patrat de pamant) din ferma.
    Retine starea curenta (ce e plantat, cand) si starea anterioara
    (ce a fost cules ultima data, pentru regulile de rotatie).
*/
class Patrat {
private:
    int legumaCurenta; // indexul legumei plantate acum, -1 daca e liber
    int ziPlantare;   // ziua in care a fost plantata leguma curenta

    int ultimaLeguma;    // indexul ultimei legume culese din acest patrat
    int ziUltimaRecolta; // ziua ultimei recolte (pentru pauza de 1 si 3 zile)
    bool aFostPlantat;   // daca patratul a fost folosit vreodata (pentru regula N/A)

public:
    // Constructor. Initializeaza patratul ca fiind gol si nefolosit.
    Patrat();

    // Gettere pentru starea curenta
    bool esteGol() const;
    int obtineLegumaCurenta() const;
    int obtineZiPlantare() const;

    // Gettere pentru starea anterioara (rotatie)
    int obtineUltimaLeguma() const;
    int obtineZiUltimaRecolta() const;
    bool aFostPlantatVreodata() const;


    // Planteaza o leguma in patrat.
    void planteaza(int indiceLeguma, int ziCurenta);

    // Marcheaza patratul ca fiind gol (dupa culegere).
    void goleste();

    // Salveaza ce leguma a fost culeasa (pentru rotatie).
    void seteazaUltimaLeguma(int indiceLeguma);

    // Salveaza ziua culegerii (pentru pauza).
    void seteazaZiUltimaRecolta(int zi);

    // Marcheaza patratul ca fiind folosit.
    void seteazaAFostPlantat(bool valoare);
};

#endif