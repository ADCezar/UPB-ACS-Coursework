#include "ferma.h"
#include <iostream>
#include <iomanip>

// Constructor. Initializeaza sumele la 0 si costul mediu la o valoare default.
Ferma::Ferma() {
    dimensiune = 0;
    numarZile = 0;
    baniInitiali = 0;
    baniCurenti = 0;
    numarLegume = 0;
    costMediuLegume = 50.0; 
}

// Gaseste indexul unei legume pe baza numelui sau.
int Ferma::gasesteIndiceLegumaDupaNume(const std::string& nume) const {
    for (int i = 0; i < numarLegume; ++i) {
        if (legume[i].obtineNume() == nume) {
            return i;
        }
    }
    return -1;
}

/*  Calculeaza scorul potential pe termen lung.
    Aceasta functie ruleaza o singura data, la incarcare.
    Estimeaza profitul viitor (K=10 pasi) pentru fiecare leguma,
    folosind constantele gasite prin tuning.
*/
void Ferma::calculeazaScorPotential() {

    const int K_ADANCIME = (numarZile > 50 ? 10 : 8);
    const double PONDERE_VIITOR = (numarZile > 50 ? 0.75 : 0.65); 

    double scorCurent[MAX_LEGUME];
    double scorPotential[MAX_LEGUME];
    double scoruriNoi[MAX_LEGUME];

    // Calcul scor de baza (profit/zi + bonusuri)
    for (int i = 0; i < numarLegume; ++i) {
        int profit = legume[i].obtinePretVanzare() - legume[i].obtineCostPlantare();
        int timp = legume[i].obtineTimpCultivare();
        
        if (timp > 0) {
            double profitPeZi = (double)profit / timp; 
            // Bonus pentru profit brut
            double bonusProfit = (profit > 200 ? 1.30 : (profit > 150 ? 1.15 : (profit > 100 ? 1.05 : 1.0)));
            scorCurent[i] = profitPeZi * bonusProfit;
            if (legume[i].obtinePoateDupaOrice()) {
                scorCurent[i] *= 1.08; // Bonus N/A
            }
        } else {
            scorCurent[i] = 0.0;
        }
        scorPotential[i] = scorCurent[i]; 
    }

    // Iteram K pasi in viitor pentru a estima lanturile de rotatie
    for (int k = 0; k < K_ADANCIME; ++k) {
        double pondere = PONDERE_VIITOR * (1.0 - k * 0.05);
        
        for (int i = 0; i < numarLegume; ++i) {
            double maxScorViitor = 0.0;
            int numOptiuni = 0;

            for (int j = 0; j < numarLegume; ++j) {
                if (i == j) continue;
                
                const Leguma& legumaViitoare = legume[j];
                if (legumaViitoare.poateFiPlantataDupa(i) || legumaViitoare.obtinePoateDupaOrice()) {
                    double scorJ = scorPotential[j];
                    if (scorJ > maxScorViitor) {
                        maxScorViitor = scorJ;
                    }
                    numOptiuni++;
                }
            }
            // Bonus pentru diversitatea optiunilor viitoare
            double bonusDiversitate = (numOptiuni > 4 ? 1.1 : (numOptiuni > 2 ? 1.05 : 1.0));
            scoruriNoi[i] = scorCurent[i] * bonusDiversitate + (maxScorViitor * pondere);
        }
        
        for (int i = 0; i < numarLegume; ++i) {
            scorPotential[i] = scoruriNoi[i];
        }
    }
    
    // Salvam scorul final in obiectul Leguma
    for (int i = 0; i < numarLegume; ++i) {
        legume[i].seteazaScorPotential(scorPotential[i]);
    }
}

/*  Alege cea mai buna leguma pentru un patrat.
    Verifica toate regulile si aplica bonusurile de "tuning"
*/
double Ferma::alegeLegumaPentruPatrat(const Patrat& patrat, int ziCurenta, int& indiceAleasa) const {
    
    indiceAleasa = -1; 

    // Pauza de 1 zi dupa culegere
    if (patrat.aFostPlantatVreodata() && ziCurenta < patrat.obtineZiUltimaRecolta() + 1) {
        return -100000.0;
    }

    int indiceUltima = patrat.obtineUltimaLeguma();
    double scorMaxim = -100000.0; 
    int zileRamase = numarZile - ziCurenta;
    
    // Logica de "suntem saraci"
    bool suntemSaraci = (baniCurenti < baniInitiali * 0.25) && (zileRamase > 12); 

    for (int i = 0; i < numarLegume; ++i) {
        const Leguma& l = legume[i];
        int cost = l.obtineCostPlantare();
        int timp = l.obtineTimpCultivare();
        int profit = l.obtinePretVanzare() - cost;

        // Validari pentru bani si timp
        if (baniCurenti < cost) continue;
        if (ziCurenta + timp > numarZile) continue;

        // Validari de rotatie
        if (!patrat.aFostPlantatVreodata()) {
            // pe patrat nou, doar N/A
            if (!l.obtinePoateDupaOrice()) continue;
        } else {
            // Pauza de 3 zile pt aceeasi leguma
            if (indiceUltima == i && ziCurenta < patrat.obtineZiUltimaRecolta() + 3) continue;
            // Rotatie prietenoasa
            if (!l.obtinePoateDupaOrice() && !l.poateFiPlantataDupa(indiceUltima)) continue;
        }

        // Pastram bani de legume N/A
        if (suntemSaraci && !l.obtinePoateDupaOrice()) {
            if (baniCurenti - cost < costMediuLegume * 0.25) continue;
        }

        // Preluam scorul de baza calculat anterior
        double scorFinal = l.obtineScorPotential();

        // Bonus N/A strategic
        if (l.obtinePoateDupaOrice() && patrat.aFostPlantatVreodata()) {
            scorFinal *= 1.25; 
        }
        
        // Bonus endgame
        if (zileRamase < 12 && timp <= 2) {
            scorFinal *= 1.15; 
        }
        // Penalizare (daca nu apuca sa fie culeasa cu 3 zile inainte de final)
        if (zileRamase < timp + 3) {
            scorFinal *= 0.85; 
        }

        // diferentiem scoruri egale
        scorFinal += (0.002 * profit) + (-0.0001 * timp) + (suntemSaraci ? (-0.001 * cost) : 0.0);

        if (scorFinal > scorMaxim) {
            scorMaxim = scorFinal;
            indiceAleasa = i;
        }
    }

    return scorMaxim; 
}


// Scrie coordonata formatata (ex: 01x05) in fisierul de iesire.
void Ferma::scrieCoordonata(std::ofstream& iesire, int linie, int coloana) const {
    iesire << std::setfill('0') << std::setw(2) << linie
           << "x"
           << std::setfill('0') << std::setw(2) << coloana
           << std::setfill(' ');
}


// Citeste fisierul de intrare, initializeaza legumele, banii, si regulile de rotatie.

bool Ferma::incarcaDinFisier(const std::string& fisierIntrare) {
    std::ifstream intrare(fisierIntrare.c_str());
    if (!intrare.is_open()) {
        std::cerr << "Nu s-a putut deschide fisierul de intrare: " << fisierIntrare << "\n";
        return false;
    }

    int dimensiune2;
    intrare >> dimensiune >> dimensiune2 >> numarZile >> baniInitiali >> numarLegume;
    baniCurenti = baniInitiali;

    double sumaCosturi = 0; 
    for (int i = 0; i < numarLegume; ++i) {
        std::string nume;
        int timp, cost, pret;
        intrare >> nume >> timp >> cost >> pret;
        legume[i].seteazaDate(nume, timp, cost, pret, i); 
        legume[i].resetareRotatie();
        sumaCosturi += cost; 
    }
    if (numarLegume > 0) {
        costMediuLegume = sumaCosturi / numarLegume;
    } else {
        costMediuLegume = 50.0;
    }
    if (costMediuLegume < 10.0) costMediuLegume = 10.0;

    // Citire sectiune rotatie
    std::string cuvantRotatie;
    int M;
    intrare >> cuvantRotatie >> M; 
    for (int i = 0; i < M; ++i) {
        std::string numeLeguma, dupa;
        intrare >> numeLeguma >> dupa;
        int indice = gasesteIndiceLegumaDupaNume(numeLeguma);
        if (indice == -1) continue;
        if (dupa == "N/A") {
            legume[indice].seteazaPoateDupaOrice(true);
        } else {
            int indiceDupa = gasesteIndiceLegumaDupaNume(dupa);
            if (indiceDupa != -1) {
                legume[indice].adaugaPermisDupa(indiceDupa);
            }
        }
    }
    intrare.close();
    
    calculeazaScorPotential();
    return true;
}

// O structura pt a stoca o actiune de plantare valida.
struct ActiunePosibila {
    int i, j;
    int legumaIdx;
    double scor;
    int cost;
};

// Functie pt a inversa doua obiecte ActiunePosibila.

void swapActiuni(ActiunePosibila& a, ActiunePosibila& b) {
    ActiunePosibila temp = a;
    a = b;
    b = temp;
}

/* Functia de "heapify" pentru a construi un Max-Heap (bazat pe scor).
    arr - Array-ul de actiuni.
    n - Marimea heap-ului.
    i - Indexul radacinii sub-arborelui.
*/
void heapify(ActiunePosibila arr[], int n, int i) {
    int largest = i; // Initializam "largest" ca radacina
    int l = 2 * i + 1; // fiu stanga
    int r = 2 * i + 2; // fiu dreapta

    // Cautam scorul cel mai mare
    if (l < n && arr[l].scor > arr[largest].scor)
        largest = l;

    if (r < n && arr[r].scor > arr[largest].scor)
        largest = r;

    // Daca "largest" nu mai e radacina, facem swap si continuam
    if (largest != i) {
        swapActiuni(arr[i], arr[largest]);
        heapify(arr, n, largest);
    }
}

/* Functia principala HeapSort. Sorteaza array-ul de actiuni.
    arr - Array-ul de actiuni.
    n - Numarul de elemente din array.
*/
void heapSortActiuni(ActiunePosibila arr[], int n) {
    // Construim un max-heap (din elemente nesortate)
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i);

    // Extragem element cu element din heap
    for (int i = n - 1; i > 0; i--) {
        // Mutam radacina curenta (maxima) la final
        swapActiuni(arr[0], arr[i]);
        // Apelam max-heapify pe heap-ul redus (fara elementul sortat)
        heapify(arr, i, 0);
    }
}

/*  Ruleaza bucla principala a simularii, zi de zi.
    Aplica strategia "Global Greedy".
*/
void Ferma::simuleaza(const std::string& fisierIesire) {
    std::ofstream iesire(fisierIesire.c_str());
    if (!iesire.is_open()) {
        std::cerr << "Nu s-a putut deschide fisierul de iesire: " << fisierIesire << "\n";
        return;
    }
    
    // Alocam array-ul de actiuni pe 'static' pentru a nu incarca stiva in fiecare zi
    static ActiunePosibila actiuniPosibile[MAX_L * MAX_L];
    
    for (int zi = 1; zi <= numarZile; ++zi) {
        
        // Etapa de culegere
        for (int i = 0; i < dimensiune; ++i) {
            for (int j = 0; j < dimensiune; ++j) {
                Patrat& p = patrate[i][j];
                if (!p.esteGol()) {
                    int indiceLeguma = p.obtineLegumaCurenta();
                    int ziPlantare = p.obtineZiPlantare();
                    int timp = legume[indiceLeguma].obtineTimpCultivare();

                    // Daca leguma e matura, o culegem
                    if (zi >= ziPlantare + timp) {
                        iesire << zi << " culege ";
                        scrieCoordonata(iesire, i, j);
                        iesire << "\n";

                        baniCurenti += legume[indiceLeguma].obtinePretVanzare();
                        p.goleste();
                        p.seteazaUltimaLeguma(indiceLeguma);
                        p.seteazaZiUltimaRecolta(zi);
                        p.seteazaAFostPlantat(true);
                    }
                }
            }
        }

        // Etapa de plantare
        
        // Colecteaza toate actiunile posibile
        int nrActiuni = 0;
        for (int i = 0; i < dimensiune; ++i) {
            for (int j = 0; j < dimensiune; ++j) {
                Patrat& p = patrate[i][j];
                if (p.esteGol()) {
                    int indiceCandidat = -1;
                    // gasim cea mai buna optiune
                    double scorPatrat = alegeLegumaPentruPatrat(p, zi, indiceCandidat);
                    
                    // Adaugam doar actiuni valide si profitabile (scor > 0)
                    if (indiceCandidat != -1 && scorPatrat > 0) { 
                        actiuniPosibile[nrActiuni].i = i;
                        actiuniPosibile[nrActiuni].j = j;
                        actiuniPosibile[nrActiuni].legumaIdx = indiceCandidat;
                        actiuniPosibile[nrActiuni].scor = scorPatrat;
                        actiuniPosibile[nrActiuni].cost = legume[indiceCandidat].obtineCostPlantare();
                        nrActiuni++;
                    }
                }
            }
        }
        
        // Sorteaza
        if (nrActiuni > 0) {
            heapSortActiuni(actiuniPosibile, nrActiuni);
        }

        // Executa (in ordinea scorului)
        // HeapSort-ul nostru sorteaza crescator (scor mic la 0, scor mare la n-1)
        for (int k = nrActiuni - 1; k >= 0; k--) {
            ActiunePosibila& act = actiuniPosibile[k];
            
            // Verificam daca avem bani, deoarece plantarile anterioare (cu scor mai mare) au consumat buget
            if (baniCurenti >= act.cost) {
                Patrat& p = patrate[act.i][act.j];
                const Leguma& l = legume[act.legumaIdx];

                p.planteaza(act.legumaIdx, zi);
                baniCurenti -= act.cost;

                iesire << zi << " planteaza ";
                scrieCoordonata(iesire, act.i, act.j);
                iesire << " " << l.obtineNume() << "\n";
            }
        }
    }

    iesire << "SUMA_FINALA: " << baniCurenti << "\n";
    iesire.close();
}