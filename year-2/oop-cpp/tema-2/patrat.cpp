#include "patrat.h"

Patrat::Patrat() {
    legumaCurenta = -1; // Gol
    ziPlantare = 0;
    ultimaLeguma = -1; // Nicio leguma anterioara
    ziUltimaRecolta = -1000000; // O valoare foarte mica, pentru a permite plantarea
    aFostPlantat = false;
}

bool Patrat::esteGol() const {
    return legumaCurenta == -1;
}

int Patrat::obtineLegumaCurenta() const {
    return legumaCurenta;
}

int Patrat::obtineZiPlantare() const {
    return ziPlantare;
}

int Patrat::obtineUltimaLeguma() const {
    return ultimaLeguma;
}

int Patrat::obtineZiUltimaRecolta() const {
    return ziUltimaRecolta;
}

bool Patrat::aFostPlantatVreodata() const {
    return aFostPlantat;
}

void Patrat::planteaza(int indiceLeguma, int ziCurenta) {
    legumaCurenta = indiceLeguma;
    ziPlantare = ziCurenta;
    aFostPlantat = true; // Marcheaza patratul ca fiind folosit
}

void Patrat::goleste() {
    legumaCurenta = -1;
    ziPlantare = 0; // Resetam ziua plantarii
}

void Patrat::seteazaUltimaLeguma(int indiceLeguma) {
    ultimaLeguma = indiceLeguma;
}

void Patrat::seteazaZiUltimaRecolta(int zi) {
    ziUltimaRecolta = zi;
}

void Patrat::seteazaAFostPlantat(bool valoare) {
    aFostPlantat = valoare;
}