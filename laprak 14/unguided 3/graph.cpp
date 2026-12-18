
#include <iostream>
#include "graph.h"

using namespace std;

void CreateGraph(Graph &G) {
    G.first = nullptr;
}

void InsertNode(Graph &G, infoGraph X) {
    adrNode P = new ElmNode;

    P->info = X;
    P->visited = 0;
    P->firstEdge = nullptr;
    P->next = nullptr;

    if (G.first == nullptr) {
        G.first = P;
    } else {
        adrNode Q = G.first;

        while (Q->next != nullptr) {
            Q = Q->next;
        }

        Q->next = P;
    }
}

void ConnectNode(adrNode N1, adrNode N2) {
    if (N1 == nullptr || N2 == nullptr) {
        return;
    }

    adrEdge E = new ElmEdge;
    E->node = N2;
    E->next = N1->firstEdge;
    N1->firstEdge = E;

    E = new ElmEdge;
    E->node = N1;
    E->next = N2->firstEdge;
    N2->firstEdge = E;
}

void PrintInfoGraph(Graph G) {
    adrNode P = G.first;

    cout << "Informasi Graph:" << endl;

    while (P != nullptr) {
        cout << P->info << " : ";

        adrEdge E = P->firstEdge;

        while (E != nullptr) {
            cout << E->node->info << " ";
            E = E->next;
        }

        cout << endl;
        P = P->next;
    }
}

void PrintBFS(Graph G, adrNode N) {
    if (N == nullptr) {
        return;
    }

    adrNode P = G.first;

    while (P != nullptr) {
        P->visited = 0;
        P = P->next;
    }

    // Membuat queue
    adrNode queue[100];
    int head = 0;
    int tail = 0;

    N->visited = 1;
    queue[tail++] = N;

    cout << "Hasil Penelusuran BFS: ";

    while (head < tail) {
        adrNode Q = queue[head++];

        cout << Q->info << " ";

        adrEdge E = Q->firstEdge;

        while (E != nullptr) {
            if (E->node->visited == 0) {
                E->node->visited = 1;
                queue[tail++] = E->node;
            }

            E = E->next;
        }
    }

    cout << endl;
}