#include "tubes.h"

void createList(ListRumahSakit &L) {
    L.firstParent = nullptr;
}

adrParent createParent(string id, string nama, string spesialis) {
    adrParent P = new ElmParent;
    P->info.idDokter = id;
    P->info.namaDokter = nama;
    P->info.spesialisasi = spesialis;
    P->firstChild = nullptr;
    P->nextParent = nullptr;
    return P;
}

void insertParent(ListRumahSakit &L, adrParent P) {
    if (L.firstParent == nullptr) {
        L.firstParent = P;
    } else {
        adrParent Q = L.firstParent;
        while (Q->nextParent != nullptr) {
            Q = Q->nextParent;
        }
        Q->nextParent = P;
    }
}

adrParent findParent(ListRumahSakit L, string idDokter) {
    adrParent P = L.firstParent;
    while (P != nullptr) {
        if (P->info.idDokter == idDokter) {
            return P;
        }
        P = P->nextParent;
    }
    return nullptr;
}

void deleteParent(ListRumahSakit &L, string idDokter) {
    adrParent P = L.firstParent;
    adrParent prev = nullptr;

    while (P != nullptr && P->info.idDokter != idDokter) {
        prev = P;
        P = P->nextParent;
    }

    if (P == nullptr) {
        cout << "[GAGAL] Dokter dengan ID " << idDokter << " tidak ditemukan.\n";
        return;
    }

    adrChild C = P->firstChild;
    while (C != nullptr) {
        adrChild tempChild = C;
        C = C->nextChild;
        delete tempChild;
    }
    P->firstChild = nullptr;

    if (prev == nullptr) {
        L.firstParent = P->nextParent;
    } else {
        prev->nextParent = P->nextParent;
    }
    cout << "[SUKSES] Data dokter " << P->info.namaDokter << " beserta seluruh pasiennya berhasil dihapus.\n";
    delete P;
}

void printParent(ListRumahSakit L) {
    cout << "\n=== DAFTAR DOKTER TERDAFTAR ===\n";
    if (L.firstParent == nullptr) {
        cout << "(Belum ada data dokter)\n";
        return;
    }
    adrParent P = L.firstParent;
    int no = 1;
    while (P != nullptr) {
        cout << no++ << ". [" << P->info.idDokter << "] " << P->info.namaDokter
             << " - Spesialis " << P->info.spesialisasi << "\n";
        P = P->nextParent;
    }
}

adrChild createChild(string id, string nama, string keluhan, string prioritas) {
    adrChild C = new ElmChild;
    C->info.idPasien = id;
    C->info.namaPasien = nama;
    C->info.keluhan = keluhan;
    C->info.prioritas = prioritas;
    C->nextChild = nullptr;
    return C;
}

void insertChild(adrParent P, adrChild C) {
    if (P == nullptr) {
        cout << "[GAGAL] Dokter tujuan tidak valid.\n";
        delete C;
        return;
    }
    if (P->firstChild == nullptr || C->info.prioritas == "Darurat") {
        C->nextChild = P->firstChild;
        P->firstChild = C;
    } else {
        adrChild Q = P->firstChild;
        while (Q->nextChild != nullptr) {
            Q = Q->nextChild;
        }
        Q->nextChild = C;
    }
}

adrChild findChild(adrParent P, string idPasien) {
    if (P == nullptr) return nullptr;
    adrChild C = P->firstChild;
    while (C != nullptr) {
        if (C->info.idPasien == idPasien) {
            return C;
        }
        C = C->nextChild;
    }
    return nullptr;
}

void deleteChild(adrParent P, string idPasien) {
    if (P == nullptr || P->firstChild == nullptr) {
        cout << "[GAGAL] Data dokter atau daftar pasien kosong.\n";
        return;
    }

    adrChild C = P->firstChild;
    adrChild prev = nullptr;

    while (C != nullptr && C->info.idPasien != idPasien) {
        prev = C;
        C = C->nextChild;
    }

    if (C == nullptr) {
        cout << "[GAGAL] Pasien dengan ID " << idPasien << " tidak ditemukan pada dokter " << P->info.namaDokter << ".\n";
        return;
    }

    if (prev == nullptr) {
        P->firstChild = C->nextChild;
    } else {
        prev->nextChild = C->nextChild;
    }

    cout << "[SUKSES] Pasien " << C->info.namaPasien << " (" << idPasien << ") selesai ditangani & dihapus dari daftar.\n";
    delete C;
}

void printChild(adrParent P) {
    if (P == nullptr) {
        cout << "[GAGAL] Dokter tidak ditemukan.\n";
        return;
    }
    cout << "\nDaftar Pasien milik " << P->info.namaDokter << " (" << P->info.spesialisasi << "):\n";
    adrChild C = P->firstChild;
    if (C == nullptr) {
        cout << "   -> Tidak ada pasien dalam antrean.\n";
        return;
    }
    int no = 1;
    while (C != nullptr) {
        cout << "   " << no++ << ". [" << C->info.idPasien << "] " << C->info.namaPasien
             << " | Keluhan: " << C->info.keluhan
             << " | Status: " << C->info.prioritas << "\n";
        C = C->nextChild;
    }
}

void printAll(ListRumahSakit L) {
    cout << "\n====================================================================\n";
    cout << "           DATA KESELURUHAN DOKTER & PASIEN RUMAH SAKIT             \n";
    cout << "====================================================================\n";
    if (L.firstParent == nullptr) {
        cout << "Data rumah sakit kosong.\n";
        return;
    }

    adrParent P = L.firstParent;
    while (P != nullptr) {
        cout << "DOKTER : [" << P->info.idDokter << "] " << P->info.namaDokter
             << " (" << P->info.spesialisasi << ")\n";
        adrChild C = P->firstChild;
        int count = 0;
        if (C == nullptr) {
            cout << "   |-- (Belum memiliki pasien)\n";
        } else {
            while (C != nullptr) {
                count++;
                cout << "   |-- [" << C->info.idPasien << "] " << C->info.namaPasien
                     << " | Keluhan: " << C->info.keluhan
                     << " | [" << C->info.prioritas << "]\n";
                C = C->nextChild;
            }
        }
        cout << "   Total Pasien Ditangani: " << count << " orang\n";
        cout << "--------------------------------------------------------------------\n";
        P = P->nextParent;
    }
}

void rujukPasien(ListRumahSakit &L, string idDokterAsal, string idDokterTujuan, string idPasien) {
    adrParent PAsal = findParent(L, idDokterAsal);
    adrParent PTujuan = findParent(L, idDokterTujuan);

    if (PAsal == nullptr || PTujuan == nullptr) {
        cout << "[GAGAL] Dokter asal atau tujuan tidak ditemukan.\n";
        return;
    }

    adrChild C = PAsal->firstChild;
    adrChild prev = nullptr;
    while (C != nullptr && C->info.idPasien != idPasien) {
        prev = C;
        C = C->nextChild;
    }

    if (C == nullptr) {
        cout << "[GAGAL] Pasien " << idPasien << " tidak ditemukan pada " << PAsal->info.namaDokter << ".\n";
        return;
    }

    if (prev == nullptr) {
        PAsal->firstChild = C->nextChild;
    } else {
        prev->nextChild = C->nextChild;
    }
    C->nextChild = nullptr;

    // Sambungkan ke dokter tujuan
    insertChild(PTujuan, C);
    cout << "[RUJUKAN SUKSES] Pasien " << C->info.namaPasien << " dipindahkan dari "
         << PAsal->info.namaDokter << " ke " << PTujuan->info.namaDokter << ".\n";
}
