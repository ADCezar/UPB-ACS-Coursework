#include "leguma.h"

Leguma::Leguma() {
    nume = "";
    timpCultivare = 0;
    costPlantare = 0;
    pretVanzare = 0;
    poateDupaOrice = false;
    numarPermiseDupa = 0;
    index = -1;
    scorPotential = 0.0;

    for (int i = 0; i < MAX_DUPA; ++i) {
        permiseDupa[i] = -1;
    }
}

void Leguma::seteazaDate(const std::string& n, int timp, int cost, int pret, int idx) {
    nume = n;
    timpCultivare = timp;
    costPlantare = cost;
    pretVanzare = pret;
    index = idx;
}

const std::string& Leguma::obtineNume() const {
    return nume;
}

int Leguma::obtineTimpCultivare() const {
    return timpCultivare;
}

int Leguma::obtineCostPlantare() const {
    return costPlantare;
}

int Leguma::obtinePretVanzare() const {
    return pretVanzare;
}

int Leguma::obtineIndex() const {
    return index;
}

double Leguma::obtineScorPotential() const {
    return scorPotential;
}

void Leguma::seteazaScorPotential(double scor) {
    scorPotential = scor;
}


void Leguma::resetareRotatie() {
    poateDupaOrice = false;
    numarPermiseDupa = 0;
    for (int i = 0; i < MAX_DUPA; ++i) {
        permiseDupa[i] = -1;
    }
}

void Leguma::seteazaPoateDupaOrice(bool valoare) {
    poateDupaOrice = valoare;
}

bool Leguma::obtinePoateDupaOrice() const {
    return poateDupaOrice;
}

void Leguma::adaugaPermisDupa(int indiceLeguma) {
    if (numarPermiseDupa < MAX_DUPA) {
        permiseDupa[numarPermiseDupa++] = indiceLeguma;
    }
}

// Verifica in array-ul 'permiseDupa' daca indexul dat exista.

bool Leguma::poateFiPlantataDupa(int indiceLegumaAnterioara) const {
    if (poateDupaOrice) {
        return true;
    }
    for (int i = 0; i < numarPermiseDupa; ++i) {
        if (permiseDupa[i] == indiceLegumaAnterioara) {
            return true;
        }
    }
    return false;
}