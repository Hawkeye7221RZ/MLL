#ifndef TUBES_H_INCLUDED
#define TUBES_H_INCLUDED

#include <iostream>
#include <string>

using namespace std;

struct InfotypePasien {
    string idPasien;
    string namaPasien;
    string keluhan;
    string prioritas; // Darurat, Rawat Inap, Rawat Jalan
};

struct InfotypeDokter {
    string idDokter;
    string namaDokter;
    string spesialisasi;
};

struct ElmChild {
    InfotypePasien info;
    ElmChild* nextChild;
};

struct ElmParent {
    InfotypeDokter info;
    ElmChild* firstChild;
    ElmParent* nextParent;
};

typedef ElmChild* adrChild;
typedef ElmParent* adrParent;

struct ListRumahSakit {
    adrParent firstParent;
};

// Dokter (Parent)
void createList(ListRumahSakit &L);
adrParent createParent(string id, string nama, string spesialis);
void insertParent(ListRumahSakit &L, adrParent P);
adrParent searchParent(ListRumahSakit L, string idDokter);
void deleteParent(ListRumahSakit &L, string idDokter);
void printParent(ListRumahSakit L);

// Pasien (Child)
adrChild createChild(string id, string nama, string keluhan, string prioritas);
void insertChild(adrParent P, adrChild C);
adrChild searchChild(adrParent P, string idPasien);
void deleteChild(adrParent P, string idPasien);
void printChild(adrParent P);

void printAll(ListRumahSakit L);


#endif // TUBES_H_INCLUDED
