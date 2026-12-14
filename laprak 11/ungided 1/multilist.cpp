#include "multilist.h"

// =====================================
// PENGECEKAN LIST KOSONG
// =====================================

bool ListEmpty(listinduk L) {
    return L.first == Nil;
}

bool ListEmptyAnak(listanak L) {
    return L.first == Nil;
}

// =====================================
// PEMBUATAN LIST
// =====================================

void CreateList(listinduk &L) {
    L.first = Nil;
    L.last = Nil;
}

void CreateListAnak(listanak &L) {
    L.first = Nil;
    L.last = Nil;
}

// =====================================
// MANAJEMEN MEMORI
// =====================================

address alokasi(infotypeinduk P) {
    address Q = new elemen_list_induk;

    Q->info = P;
    CreateListAnak(Q->lanak);
    Q->next = Nil;
    Q->prev = Nil;

    return Q;
}

address_anak alokasiAnak(infotypeanak P) {
    address_anak Q = new elemen_list_anak;

    Q->info = P;
    Q->next = Nil;
    Q->prev = Nil;

    return Q;
}

void dealokasi(address P) {
    if (P != Nil) {
        delete P;
    }
}

void dealokasiAnak(address_anak P) {
    if (P != Nil) {
        delete P;
    }
}

// =====================================
// PENCARIAN ELEMEN
// =====================================

address findElm(listinduk L, infotypeinduk X) {
    address P = L.first;

    while (P != Nil) {
        if (P->info == X) {
            return P;
        }
        P = P->next;
    }

    return Nil;
}

address_anak findElm(listanak Lanak, infotypeanak X) {
    address_anak P = Lanak.first;

    while (P != Nil) {
        if (P->info == X) {
            return P;
        }
        P = P->next;
    }

    return Nil;
}

bool fFindElm(listinduk L, address P) {
    address Q = L.first;

    while (Q != Nil) {
        if (Q == P) {
            return true;
        }
        Q = Q->next;
    }

    return false;
}

bool fFindElmanak(listanak Lanak, address_anak P) {
    address_anak Q = Lanak.first;

    while (Q != Nil) {
        if (Q == P) {
            return true;
        }
        Q = Q->next;
    }

    return false;
}

address findBefore(listinduk L, address P) {
    if (L.first == Nil || P == L.first) {
        return Nil;
    }

    address Q = L.first;

    while (Q != Nil && Q->next != P) {
        Q = Q->next;
    }

    return Q;
}

address_anak findBeforeAnak(
    listanak Lanak, infotypeinduk X, address_anak P
) {
    if (Lanak.first == Nil || P == Lanak.first) {
        return Nil;
    }

    address_anak Q = Lanak.first;

    while (Q != Nil && Q->next != P) {
        Q = Q->next;
    }

    return Q;
}

// =====================================
// INSERT INDUK
// =====================================

void insertFirst(listinduk &L, address P) {
    if (P == Nil) return;

    if (L.first == Nil) {
        L.first = P;
        L.last = P;
    } else {
        P->next = L.first;
        L.first->prev = P;
        L.first = P;
    }
}

void insertAfter(listinduk &L, address P, address Prec) {
    if (P == Nil || Prec == Nil) return;
    if (!fFindElm(L, Prec)) return;

    P->prev = Prec;
    P->next = Prec->next;

    if (Prec->next != Nil) {
        Prec->next->prev = P;
    } else {
        L.last = P;
    }

    Prec->next = P;
}

void insertLast(listinduk &L, address P) {
    if (P == Nil) return;

    if (L.first == Nil) {
        insertFirst(L, P);
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

// =====================================
// INSERT ANAK
// =====================================

void insertFirstAnak(listanak &L, address_anak P) {
    if (P == Nil) return;

    if (L.first == Nil) {
        L.first = P;
        L.last = P;
    } else {
        P->next = L.first;
        L.first->prev = P;
        L.first = P;
    }
}

void insertAfterAnak(
    listanak &L, address_anak P, address_anak Prec
) {
    if (P == Nil || Prec == Nil) return;
    if (!fFindElmanak(L, Prec)) return;

    P->prev = Prec;
    P->next = Prec->next;

    if (Prec->next != Nil) {
        Prec->next->prev = P;
    } else {
        L.last = P;
    }

    Prec->next = P;
}

void insertLastAnak(listanak &L, address_anak P) {
    if (P == Nil) return;

    if (L.first == Nil) {
        insertFirstAnak(L, P);
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

// =====================================
// DELETE INDUK
// =====================================

void delFirst(listinduk &L, address &P) {
    P = Nil;

    if (L.first == Nil) return;

    P = L.first;
    L.first = P->next;

    if (L.first == Nil) {
        L.last = Nil;
    } else {
        L.first->prev = Nil;
    }

    P->next = Nil;
    P->prev = Nil;
}

void delLast(listinduk &L, address &P) {
    P = Nil;

    if (L.last == Nil) return;

    P = L.last;
    L.last = P->prev;

    if (L.last == Nil) {
        L.first = Nil;
    } else {
        L.last->next = Nil;
    }

    P->next = Nil;
    P->prev = Nil;
}

void delAfter(listinduk &L, address &P, address Prec) {
    P = Nil;

    if (Prec == Nil || Prec->next == Nil) return;
    if (!fFindElm(L, Prec)) return;

    P = Prec->next;
    Prec->next = P->next;

    if (P->next != Nil) {
        P->next->prev = Prec;
    } else {
        L.last = Prec;
    }

    P->next = Nil;
    P->prev = Nil;
}

void delP(listinduk &L, infotypeinduk X) {
    address P = findElm(L, X);
    if (P == Nil) return;
    address_anak A;

    while (!ListEmptyAnak(P->lanak)) {
        delFirstAnak(P->lanak, A);
        dealokasiAnak(A);
    }

    if (P == L.first) {
        delFirst(L, P);
    } else if (P == L.last) {
        delLast(L, P);
    } else {
        address Prec = P->prev;
        delAfter(L, P, Prec);
    }

    dealokasi(P);
}

// =====================================
// DELETE ANAK
// =====================================

void delFirstAnak(listanak &L, address_anak &P) {
    P = Nil;

    if (L.first == Nil) return;

    P = L.first;
    L.first = P->next;

    if (L.first == Nil) {
        L.last = Nil;
    } else {
        L.first->prev = Nil;
    }

    P->next = Nil;
    P->prev = Nil;
}

void delLastAnak(listanak &L, address_anak &P) {
    P = Nil;

    if (L.last == Nil) return;

    P = L.last;
    L.last = P->prev;

    if (L.last == Nil) {
        L.first = Nil;
    } else {
        L.last->next = Nil;
    }

    P->next = Nil;
    P->prev = Nil;
}

void delAfterAnak(
    listanak &L, address_anak &P, address_anak Prec
) {
    P = Nil;

    if (Prec == Nil || Prec->next == Nil) return;
    if (!fFindElmanak(L, Prec)) return;

    P = Prec->next;
    Prec->next = P->next;

    if (P->next != Nil) {
        P->next->prev = Prec;
    } else {
        L.last = Prec;
    }

    P->next = Nil;
    P->prev = Nil;
}

void delPAnak(listanak &L, infotypeanak X) {
    address_anak P = findElm(L, X);

    if (P == Nil) return;

    if (P == L.first) {
        delFirstAnak(L, P);
    } else if (P == L.last) {
        delLastAnak(L, P);
    } else {
        address_anak Prec = P->prev;
        delAfterAnak(L, P, Prec);
    }

    dealokasiAnak(P);
}

// =====================================
// MENAMPILKAN DATA
// =====================================

void printInfoAnak(listanak Lanak) {
    address_anak P = Lanak.first;

    while (P != Nil) {
        cout << "   Anak : " << P->info << endl;
        P = P->next;
    }
}

void printInfo(list L) {
    address P = L.first;

    if (P == Nil) {
        cout << "List kosong." << endl;
        return;
    }

    while (P != Nil) {
        cout << "Induk : " << P->info << endl;

        printInfoAnak(P->lanak);

        cout << endl;
        P = P->next;
    }
}

// =====================================
// MENGHITUNG JUMLAH ELEMEN
// =====================================

int nbList(list L) {
    int jumlah = 0;
    address P = L.first;

    while (P != Nil) {
        jumlah++;
        P = P->next;
    }

    return jumlah;
}

int nbListAnak(listanak Lanak) {
    int jumlah = 0;
    address_anak P = Lanak.first;

    while (P != Nil) {
        jumlah++;
        P = P->next;
    }

    return jumlah;
}

// =====================================
// MENGHAPUS SEMUA ELEMEN
// =====================================

void delAll(listinduk &L) {
    address P;

    while (!ListEmpty(L)) {
        delFirst(L, P);

        address_anak A;

        while (!ListEmptyAnak(P->lanak)) {
            delFirstAnak(P->lanak, A);
            dealokasiAnak(A);
        }

        dealokasi(P);
    }
}