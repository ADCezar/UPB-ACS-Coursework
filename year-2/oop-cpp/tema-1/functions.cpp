#include "functions.h"

void citireDate(student* &studenti, int &n, int &k, const char *catalog_in, const char *catalog_out){
    ifstream in(catalog_in);
    if(!in){
        cerr << "Eroare la deschiderea fisierului de intrare"; //protection IV
        exit(1);
    }

    in >> n >> k;
    if(n == 0 || k == 0){

        ofstream out(catalog_out); //in cazul in care n sau k sunt 0, generam capul de tabel in fisierul catalog.out si ne oprim
                                                                       //                        ^
        if(!out){                                                     /*                        /|\                                          */
            cerr << "Eroare la deschiderea fisierului de iesire\n";  //protection V              |
            in.close();                                             //                           |
            exit(1);                                               //                            |
        }                                                         //                             |
                                                                 //                              |
        out << "+----------------------+--------+-------+\n";   //                               |
        out << "| Nume                 | Varsta | Medie |\n";  // --------------------------------
        out << "+----------------------+--------+-------+\n";
        out.close();
        return; 
    }

    studenti = new student[n]; //alocare dinamica pentru vectorul "studenti"

    for(int i = 0; i < n; i++){
        in >> studenti[i].nume >> studenti[i].varsta >> studenti[i].m; //citim numele, varsta, numarul de note

        studenti[i].note = new float[studenti[i].m]; //alocam memorie pentru vectorul de note

        for(int j = 0; j < studenti[i].m; j++){
            in >> studenti[i].note[j];  //citim notele
        }
    }

    in.close();
}

void calculatorMedie(student* studenti, int n, int k){
    for(int i = 0; i < n; i++){
        studenti[i].medie = 0.0;
        for(int j = 0; j < studenti[i].m; j++){
            studenti[i].medie += studenti[i].note[j]; //stochez in medie suma notelor, pentru a calcula ulterior media prin impartirea la nr. de note
        }
        studenti[i].medie = (int)((studenti[i].medie / studenti[i].m) * 100 + 0.5) / 100.0; 
    }   //formula pt rotunjire, calculez media in sutimi, adun 0.5 pentru aproximare in plus la 2 zecimale, 
}       //apoi transform in int ca sa scap de restul zecimalelor si impart la 100 pentru a obtine media finala

void eliberareMemorie(student* &studenti, int n){
    for(int i = 0; i < n; i++){     //self explanatory
        delete[] studenti[i].note;
    }
    delete[] studenti;
    studenti = nullptr;
}

void sortare(student* &studenti, int n){
    student aux;

    for(int i = 0; i < n; i++){    //aici as fi putut sa fac un singur if cu toate cazurile cu "||", dar pentru lizibilitate am lasat asa
        for(int j = i + 1; j < n; j++){
            if(studenti[i].medie < studenti[j].medie){  //sortare in functie de medie
                aux = studenti[j];
                studenti[j] = studenti[i];
                studenti[i] = aux;
            }
            else if(studenti[i].medie == studenti[j].medie){    //sortare lexicografica la medie egala
                if(strcmp(studenti[i].nume, studenti[j].nume) > 0){
                    aux = studenti[j];
                    studenti[j] = studenti[i];
                    studenti[i] = aux;
                }
                else if(strcmp(studenti[i].nume, studenti[j].nume) == 0){ 
                    if(studenti[i].varsta > studenti[j].varsta){    //sortare dupa varsta, crescator, daca media si numele sunt la fel
                        aux = studenti[j];
                        studenti[j] = studenti[i];
                        studenti[i] = aux;
                    }
                }
            }
        }
    }
}

void scriereDate(student* studenti, int k, const char *catalog_out){
    ofstream out(catalog_out);
    
    if(!out){   //protection V
        cerr << "Eroare la deschiderea fisierului de iesire\n";
        exit(1);
    }

    out << "+----------------------+--------+-------+" << endl; //cap tabel
    out << "| Nume                 | Varsta | Medie |" << endl;
    out << "+----------------------+--------+-------+" << endl;
    
    char numeFormatat[21], varstaFormatata[16], medieFormatata[16]; //pe astea le umplem cu spatii fixe, iar apoi adaugam pe primele x pozitii
                                                                 //informatia de adaugat in tabel, pentru a respecta formatul tabelului
    for(int i = 0; i < k; i++){                                 //          ^
                                                                /*         /|\                                                              */  
        memset(numeFormatat, ' ', 20);                          //          |
        numeFormatat[20] = '\0';                                //      Da  |
        for(int j = 0; j < (int)strlen(studenti[i].nume) && j < 20; j++){ //aici primeam un warning si am trecut la int, strlen returneaza unsigned long (size_t, mereu pozitiv)
            numeFormatat[j] = studenti[i].nume[j]; 
        }

        snprintf(varstaFormatata, sizeof(varstaFormatata), "%-6d", studenti[i].varsta);
        snprintf(medieFormatata, sizeof(medieFormatata), "%-5.2f", studenti[i].medie);

        out << "| " << numeFormatat << " | " << varstaFormatata << " | " << medieFormatata << " |" << endl; //adaugam info in tabel
    }
    
    if(k > 0){
        out << "+----------------------+--------+-------+" << endl; //inchidem tabelul
    }

    out.close();
    
}