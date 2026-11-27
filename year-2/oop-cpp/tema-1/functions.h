#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdio>
#include <cmath>
using namespace std;

struct student {
    char nume[21];
    int varsta;
    int m;
    float *note;
    float medie;
};

void citireDate(student* &studenti, int &n, int &k, const char *catalog_in, const char *catalog_out);
void calculatorMedie(student* studenti, int n, int k);
void eliberareMemorie(student* &studenti, int n);
void sortare(student* &studenti, int n);
void scriereDate(student* studenti, int k, const char *catalog);

#endif