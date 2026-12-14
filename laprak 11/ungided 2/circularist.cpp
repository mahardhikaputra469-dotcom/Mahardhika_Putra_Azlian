#include "circularist.h"

void CreateList(List &L) {
    L.First = nullptr;
}

address alokasi(infotype x) {
    address P = new ElmList;

    P->info = x;
    P->next = P;
    P->prev = P;

    return P;
}

void dealokasi(address &P) {
    if (P != nullptr) {
        delete P;
        P = nullptr;
    }
}

void insertFirst(List &L, address P) {
    if (P == nullptr) return;

    if (L.First == nullptr) {
        P->next = P;
        P->prev = P;
        L.First = P;
    } else {
        address last = L.First->prev;

        P->next = L.First;
        P->prev = last;

        last->next = P;
        L.First->prev = P;

        L.First = P;
    }
}

void insertAfter(List &L, address Prec, address P) {
    if (L.First == nullptr || Prec == nullptr || P == nullptr)
        return;

    P->next = Prec->next;
    P->prev = Prec;

    Prec->next->prev = P;
    Prec->next = P;
}

void insertLast(List &L, address P) {
    if (P == nullptr) return;

    if (L.First == nullptr) {
        insertFirst(L, P);
    } else {
        address last = L.First->prev;

        P->next = L.First;
        P->prev = last;

        last->next = P;
        L.First->prev = P;
    }
}

void deleteFirst(List &L, address &P) {
    P = nullptr;

    if (L.First == nullptr) return;

    P = L.First;

    if (L.First->next == L.First) {
        L.First = nullptr;
    } else {
        address last = L.First->prev;

        L.First = L.First->next;
        L.First->prev = last;
        last->next = L.First;
    }

    P->next = nullptr;
    P->prev = nullptr;
}

void deleteAfter(List &L, address Prec, address &P) {
    P = nullptr;

    if (L.First == nullptr || Prec == nullptr)
        return;

    if (Prec->next == Prec) return;

    P = Prec->next;

    if (P == L.First) {
        L.First = L.First->next;
    }

    Prec->next = P->next;
    P->next->prev = Prec;

    P->next = nullptr;
    P->prev = nullptr;
}

void deleteLast(List &L, address &P) {
    P = nullptr;

    if (L.First == nullptr) return;

    P = L.First->prev;

    if (P == L.First) {
        L.First = nullptr;
    } else {
        address last = P->prev;

        last->next = L.First;
        L.First->prev = last;
    }

    P->next = nullptr;
    P->prev = nullptr;
}

address findElm(List L, infotype x) {
    if (L.First == nullptr) return nullptr;

    address P = L.First;

    do {
        if (P->info.nim == x.nim) {
            return P;
        }

        P = P->next;
    } while (P != L.First);

    return nullptr;
}

void printInfo(List L) {
    if (L.First == nullptr) {
        cout << "List kosong." << endl;
        return;
    }

    address P = L.First;

    do {
        cout << "Nama : " << P->info.nama << endl;
        cout << "NIM  : " << P->info.nim << endl;
        cout << "L/P  : " << P->info.jenis_kelamin << endl;

        cout << "IPK  : ";
        if (P->info.ipk == (int)P->info.ipk) {
            cout << fixed << setprecision(1) << P->info.ipk;
        } else {
            cout << defaultfloat << setprecision(3) << P->info.ipk;
        }

        cout << endl << endl;

        P = P->next;
    } while (P != L.First);
}

// Membuat data mahasiswa
address createData(string nama, string nim, char jenis_kelamin, float ipk) {
    infotype x;

    x.nama = nama;
    x.nim = nim;
    x.jenis_kelamin = jenis_kelamin;
    x.ipk = ipk;

    return alokasi(x);
}
