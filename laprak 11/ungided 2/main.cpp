#include "circularist.h"

int main() {
    List L;
    address P1 = nullptr;
    address P2 = nullptr;
    infotype x;

    CreateList(L);

    cout << "=== INSERT FIRST, LAST, DAN AFTER ===" << endl << endl;

    P1 = createData("Danu", "04", 'l', 4.0);
    insertFirst(L, P1);

    P1 = createData("Bobi", "02", 'l', 3.71);
    insertFirst(L, P1);

    P1 = createData("Ali", "01", 'l', 3.3);
    insertFirst(L, P1);

    x.nim = "02";
    P1 = findElm(L, x);

    P2 = createData("Cindi", "03", 'p', 3.5);
    insertAfter(L, P1, P2);

    x.nim = "04";
    P1 = findElm(L, x);

    P2 = createData("Eli", "05", 'p', 3.4);
    insertAfter(L, P1, P2);

    x.nim = "05";
    P1 = findElm(L, x);

    P2 = createData("Fahmi", "06", 'l', 3.45);
    insertAfter(L, P1, P2);

    P1 = createData("Gita", "07", 'p', 3.75);
    insertLast(L, P1);

    P1 = createData("Hilmi", "08", 'l', 3.3);
    insertLast(L, P1);
    printInfo(L);

    return 0;
}
