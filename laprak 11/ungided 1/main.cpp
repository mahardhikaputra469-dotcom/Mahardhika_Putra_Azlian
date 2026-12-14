#include "multilist.h"

void tampilkanList(listinduk L) {
    if (ListEmpty(L)) {
        cout << "List Induk Kosong." << endl;
        return;
    }

    address P = L.first;

    while (P != Nil) {
        cout << "Induk [" << P->info << "] -> Anak: ";

        if (ListEmptyAnak(P->lanak)) {
            cout << "(kosong)";
        } else {
            address_anak A = P->lanak.first;

            while (A != Nil) {
                cout << A->info;

                if (A->next != Nil) {
                    cout << " <-> ";
                }

                A = A->next;
            }
        }

        cout << endl;
        P = P->next;
    }
}

int main() {
    listinduk L;
    address P;
    address_anak A;

    CreateList(L);

    // =================================
    // 1. INSERT INDUK
    // =================================

    cout << "=== 1. INSERT INDUK ===" << endl;

    P = alokasi(10);
    insertFirst(L, P);

    P = alokasi(20);
    insertLast(L, P);

    P = alokasi(30);
    insertLast(L, P);

    tampilkanList(L);
    cout << "Jumlah Induk: " << nbList(L) << endl;

    // =================================
    // 2. INSERT ANAK
    // =================================

    cout << "\n=== 2. INSERT ANAK ===" << endl;

    // Anak untuk induk 10
    P = findElm(L, 10);

    A = alokasiAnak(101);
    insertFirstAnak(P->lanak, A);

    A = alokasiAnak(102);
    insertLastAnak(P->lanak, A);

    A = alokasiAnak(103);
    insertLastAnak(P->lanak, A);

    P = findElm(L, 20);

    A = alokasiAnak(201);
    insertFirstAnak(P->lanak, A);

    A = alokasiAnak(202);
    insertLastAnak(P->lanak, A);

    tampilkanList(L);

    P = findElm(L, 10);
    cout << "Jumlah Anak pada Induk 10: "
         << nbListAnak(P->lanak) << endl;

    // =================================
    // 3. DELETE ANAK
    // =================================

    cout << "\n=== 3. DELETE ANAK (102 dari Induk 10) ===" << endl;

    P = findElm(L, 10);

    delPAnak(P->lanak, 102);

    tampilkanList(L);

    // =================================
    // 4. DELETE INDUK
    // =================================

    cout << "\n=== 4. DELETE INDUK (Induk 20 beserta anaknya) ===" << endl;

    delP(L, 20);

    tampilkanList(L);

    cout << "Jumlah Induk sekarang: "
         << nbList(L) << endl;

    // =================================
    // 5. DELETE ALL
    // =================================

    cout << "\n=== 5. DELETE ALL ===" << endl;

    delAll(L);

    tampilkanList(L);

    return 0;
}