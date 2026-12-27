#include <iostream>

#include "tubes.h"

int main() {
    ListRumahSakit RS;
    createList(RS);

    //Insert 3 Parent (Dokter)
    insertParent(RS, createParent("DR01", "dr. Hendra Wijaya, Sp.PD", "Penyakit Dalam"));
    insertParent(RS, createParent("DR02", "dr. Sinta Maharani, Sp.A", "Spesialis Anak"));
    insertParent(RS, createParent("DR03", "dr. Bima Pratama, Sp.JP", "Spesialis Jantung"));

    //Insert 5 Child (Pasien) ke masing-masing Parent atau Dokter
    adrParent d1 = findParent(RS, "DR01");
    adrParent d2 = findParent(RS, "DR02");
    adrParent d3 = findParent(RS, "DR03");

    insertChild(d1, createChild("PS01", "Andi Saputra", "Demam Tifoid", "Rawat Inap"));
    insertChild(d1, createChild("PS02", "Citra Lestari", "Gastritis Akut", "Rawat Jalan"));
    insertChild(d2, createChild("PS03", "Rara Azzahra", "DBD Anak", "Darurat"));
    insertChild(d2, createChild("PS04", "Dika Ramadhan", "ISPA Ringan", "Rawat Jalan"));
    insertChild(d3, createChild("PS05", "Budi Santoso", "Nyeri Dada", "Darurat"));
    insertChild(d3, createChild("PS06", "Nadia Putri", "Hipertensi", "Rawat Jalan"));

    cout << ">>> KONDISI AWAL DATA RUMAH SAKIT <<<";
    printAll(RS);

    cout << "\n>>> PENGUJIAN PENCARIAN (FIND) <<<\n";
    adrParent cariDok = findParent(RS, "DR02");
    if (cariDok != nullptr) {
        cout << "Dokter ditemukan: " << cariDok->info.namaDokter << "\n";
        adrChild cariPas = findChild(cariDok, "PS04");
        if (cariPas != nullptr) {
            cout << "Pasien ditemukan pada dokter tersebut: " << cariPas->info.namaPasien
                 << " (Keluhan: " << cariPas->info.keluhan << ")\n";
        }
    }

    cout << "\n>>> PENGUJIAN FITUR RUJUK PASIEN <<<\n";
    rujukPasien(RS, "DR01", "DR03", "PS02");

    cout << "\n>>> PENGUJIAN PENGHAPUSAN CHILD & PARENT <<<\n";
    deleteChild(d2, "PS04");      // Hapus 1 pasien dari DR02
    deleteParent(RS, "DR01");     // Hapus dokter DR01 beserta sisa pasiennya
    cout << "\n>>> KONDISI AKHIR SETELAH OPERASI <<<";
    printAll(RS);

    return 0;
}
