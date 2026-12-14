# <h1 align="center">Laporan Praktikum Modul 13 MULTI LINKED LIST</h1>
<p align="center">Mahardhika Putra Azlian - 109082500025</p>

## Dasar Teori
Multi Linked List (MLL) merupakan salah satu struktur data yang digunakan untuk menyimpan dan mengelola data yang memiliki hubungan antara satu elemen dengan elemen lainnya. Struktur ini terdiri dari beberapa linked list yang saling terhubung, yaitu list induk (parent) dan list anak (child). Setiap data induk dapat memiliki beberapa data anak yang terhubung melalui pointer. Dalam penerapannya, Multi Linked List memudahkan pengelolaan data yang memiliki hubungan bertingkat, seperti kategori makanan dan menu makanan pada sebuah restoran. Setiap kategori dapat memiliki beberapa menu yang saling terhubung. Operasi dasar pada Multi Linked List meliputi penambahan data (insert), pencarian data (search), pengubahan data (update), penghapusan data (delete), dan penampilan seluruh data (display). Selain itu, penggunaan pointer memungkinkan setiap elemen saling terhubung secara dinamis sehingga pengelolaan data menjadi lebih fleksibel. Dengan menggunakan struktur data Multi Linked List, data dapat dikelompokkan dan dikelola secara terstruktur sesuai hubungan antara data induk dan data anak.

## Guided 

### 1. mll.h

```C++
#ifndef MLL_H
#define MLL_H

#include <iostream>
#include <string>

using namespace std;

struct DataMakanan
{
    string idMakanan;
    string namaMakanan;
    float harga;
};

struct KategoriMakanan
{
    string idKategori;
    string namaKategori;
};

typedef struct nodeParent *NodeParent;
typedef struct nodeChild *NodeChild;

struct nodeChild
{
    DataMakanan isidata;
    NodeChild next;
    NodeChild prev;
};

struct listAnak
{
    NodeChild first;
    NodeChild last;
};

struct nodeParent
{
    KategoriMakanan isidata;
    NodeParent next;
    NodeParent prev;
    listAnak L_Anak;
};

struct listInduk
{
    NodeParent first;
    NodeParent last;
};

// isEmpty & create list
bool isEmptyInduk(listInduk LInduk);
bool isEmptyAnak(listAnak LAnak);
void createListInduk(listInduk &LInduk);
void createListAnak(listAnak &LAnak);

// alokasi & dealokasi
NodeParent alokasiNodeParent(string idKategori, string namaKategori);
NodeChild alokasiNodeChild(string idMakanan, string namaMakanan, float harga);
void dealokasiNodeChild(NodeChild &nodeAnak);
void dealokasiNodeParent(NodeParent &nodeInduk);

// operasi pada parent
void insertFirstParent(listInduk &LInduk, NodeParent nodeBaruParent);
void insertLastParent(listInduk &LInduk, NodeParent nodeBaruParent);
void insertAfterParent(listInduk &LInduk, NodeParent nodeBaruParent, NodeParent nodePrevParent);
void deleteFirstParent(listInduk &LInduk);
void deleteLastParent(listInduk &LInduk);
void deleteAfterParent(listInduk &LInduk, NodeParent nodePrev);
void findParentByID(listInduk &LInduk, string IDCari);
void updateDataParentByID(listInduk &LInduk, string IDCari, string newNamaKategori);

// operasi pada child
void insertFirstChild(listAnak &LAnak, NodeChild nodeBaruChild);
void insertLastChild(listAnak &LAnak, NodeChild nodeBaruChild);
void insertAfterChild(listAnak &LAnak, NodeChild nodeBaruChild, NodeChild nodePrevChild);
void deleteFirstChild(listAnak &LAnak);
void deleteLastChild(listAnak &LAnak);
void deleteAfterChild(listAnak &LAnak, NodeChild nodePrev);
void findChildByID(listInduk &LInduk, string IDCari);
void updateDataChildByID(listInduk &LInduk, string IDCari, string newNamaMakanan, float newHarga);

// operasi print
void printStrukturMLL(listInduk &LInduk);
void printListInduk(listInduk &LInduk);
void printListAnak(listInduk &LInduk, NodeParent nodeInduk);

// operasi hapus list
void hapusListInduk(listInduk &LInduk);
void hapusListAnak(listAnak &LAnak);

#endif
```

### mll.cpp

```C++
#include "mll.h"
#include <iostream>
#include <string>

using namespace std;

// isEmpty & create list
bool isEmptyInduk(listInduk LInduk)
{
    if (LInduk.first == NULL)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool isEmptyAnak(listAnak LAnak)
{
    if (LAnak.first == NULL)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void createListInduk(listInduk &LInduk)
{
    LInduk.first = LInduk.last = NULL;
}

void createListAnak(listAnak &LAnak)
{
    LAnak.first = LAnak.last = NULL;
}

// alokasi & dealokasi
NodeParent alokasiNodeParent(string idKategori, string namaKategori)
{
    NodeParent nodeBaruParent = new nodeParent;
    nodeBaruParent->isidata.idKategori = idKategori;
    nodeBaruParent->isidata.namaKategori = namaKategori;
    nodeBaruParent->next = NULL;
    nodeBaruParent->prev = NULL;
    createListAnak(nodeBaruParent->L_Anak);
    return nodeBaruParent;
}

NodeChild alokasiNodeChild(string idMakanan, string namaMakanan, float harga)
{
    NodeChild nodeBaruChild = new nodeChild;
    nodeBaruChild->isidata.idMakanan = idMakanan;
    nodeBaruChild->isidata.namaMakanan = namaMakanan;
    nodeBaruChild->isidata.harga = harga;
    nodeBaruChild->next = NULL;
    nodeBaruChild->prev = NULL;
    return nodeBaruChild;
}

void dealokasiNodeChild(NodeChild &nodeAnak)
{
    if (nodeAnak != NULL)
    {
        nodeAnak->next = nodeAnak->prev = NULL;
        delete nodeAnak;
        nodeAnak = NULL;
    }
}

void dealokasiNodeParent(NodeParent &nodeInduk)
{
    if (nodeInduk != NULL)
    {
        nodeInduk->next = nodeInduk->prev = NULL;
        delete nodeInduk;
        nodeInduk = NULL;
    }
}

// operasi pada parent
void insertFirstParent(listInduk &LInduk, NodeParent nodeBaruParent)
{
    if (isEmptyInduk(LInduk) == true)
    {
        LInduk.first = LInduk.last = nodeBaruParent;
    }
    else
    {
        nodeBaruParent->next = LInduk.first;
        LInduk.first->prev = nodeBaruParent;
        LInduk.first = nodeBaruParent;
    }
    cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam urutan pertama di list Induk!" << endl;
}

void insertLastParent(listInduk &LInduk, NodeParent nodeBaruParent)
{
    if (isEmptyInduk(LInduk) == true)
    {
        LInduk.first = LInduk.last = nodeBaruParent;
    }
    else
    {
        nodeBaruParent->prev = LInduk.last;
        LInduk.last->next = nodeBaruParent;
        LInduk.last = nodeBaruParent;
    }
    cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam urutan terakhir di list Induk!" << endl;
}

void insertAfterParent(listInduk &LInduk, NodeParent nodeBaruParent, NodeParent nodePrevParent)
{
    if (nodePrevParent == NULL)
    {
        cout << "Node Prev Parent tidak valid!" << endl;
    }
    else
    {
        if (nodePrevParent == LInduk.last)
        {
            insertLastParent(LInduk, nodeBaruParent);
            return;
        }
        else
        {
            nodeBaruParent->next = nodePrevParent->next;
            nodeBaruParent->prev = nodePrevParent;
            (nodePrevParent->next)->prev = nodeBaruParent;
            nodePrevParent->next = nodeBaruParent;
            cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam list induk setelah node parent " << nodePrevParent->isidata.namaKategori << endl;
        }
    }
}

void deleteFirstParent(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeHapus = LInduk.first;
        if (LInduk.first == LInduk.last)
        { // KASUS KHUSUS 1 ELEMEN
            LInduk.first = NULL;
            LInduk.last = NULL;
        }
        else
        {
            LInduk.first = LInduk.first->next;
            LInduk.first->prev = NULL;
            nodeHapus->next = NULL;
        }
        if (nodeHapus->L_Anak.first != NULL)
        {
            hapusListAnak(nodeHapus->L_Anak);
        }
        dealokasiNodeParent(nodeHapus);
        cout << "Node pertama list induk berhasil dihapus beserta anak-anaknya!" << endl;
    }
}

void deleteLastParent(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeHapus = LInduk.last;
        if (LInduk.first == LInduk.last)
        {
            LInduk.first = NULL;
            LInduk.last = NULL;
        }
        else
        {
            LInduk.last = LInduk.last->prev;
            nodeHapus->prev = NULL;
            LInduk.last->next = NULL;
        }
        if (nodeHapus->L_Anak.first != NULL)
        {
            hapusListAnak(nodeHapus->L_Anak);
        }
        dealokasiNodeParent(nodeHapus);
        cout << "Node terakhir list induk berhasil dihapus beserta anak-anaknya!" << endl;
    }
}

void deleteAfterParent(listInduk &LInduk, NodeParent nodePrev)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        if (nodePrev != NULL && nodePrev->next != NULL)
        {
            NodeParent nodeHapus = nodePrev->next;
            nodePrev->next = nodeHapus->next;
            if (nodeHapus->next != NULL)
            {
                (nodeHapus->next)->prev = nodePrev;
            }
            else
            {
                LInduk.last = nodePrev;
            }
            nodeHapus->next = NULL;
            if (nodeHapus->L_Anak.first != NULL)
            {
                hapusListAnak(nodeHapus->L_Anak);
            }
            dealokasiNodeParent(nodeHapus);
            cout << "Node parent setelah node " << nodePrev->isidata.namaKategori << " berhasil dihapus beserta anak-anaknya!" << endl;
        }
        else
        {
            cout << "Node prev tidak valid!" << endl;
        }
    }
}

void findParentByID(listInduk &LInduk, string IDCari)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantu = LInduk.first;
        int index = 1;
        int ketemu = false;
        while (nodeBantu != NULL)
        {
            if (nodeBantu->isidata.idKategori == IDCari)
            {
                cout << "Data ID parent ditemukan pada list induk posisi ke-" << index << "!" << endl;
                cout << "ID : " << nodeBantu->isidata.idKategori << endl;
                cout << "Posisi dalam list induk : posisi ke-" << index << endl;
                cout << "Nama Kategori : " << nodeBantu->isidata.namaKategori << endl;
                ketemu = true;
                break;
            }
            else
            {
                nodeBantu = nodeBantu->next;
                index++;
            }
        }
        if (!ketemu)
        {
            cout << "Data ID parent tidak ditemukan didalam list induk!" << endl;
        }
    }
}

void updateDataParentByID(listInduk &LInduk, string IDCari, string newNamaKategori)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantu = LInduk.first;
        bool ketemu = false;
        while (nodeBantu != NULL)
        {
            if (nodeBantu->isidata.idKategori == IDCari)
            {
                // Proses Update
                nodeBantu->isidata.namaKategori = newNamaKategori;
                cout << "Update Parent Berhasil!" << endl;
                cout << "Node parent dengan ID " << IDCari << " berhasil diupdate menjadi : " << endl;
                cout << "Nama Kategori baru  : " << newNamaKategori << endl;
                ketemu = true;
                break;
            }
            else
            {
                nodeBantu = nodeBantu->next;
            }
        }
        if (!ketemu)
        {
            cout << "Parent dengan ID " << IDCari << " tidak ditemukan" << endl;
        }
    }
}

// operasi pada child
void insertFirstChild(listAnak &LAnak, NodeChild nodeBaruChild)
{
    if (isEmptyAnak(LAnak))
    {
        LAnak.first = LAnak.last = nodeBaruChild;
    }
    else
    {
        nodeBaruChild->next = LAnak.first;
        LAnak.first->prev = nodeBaruChild;
        LAnak.first = nodeBaruChild;
    }
    cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam urutan pertama di list Anak!" << endl;
}

void insertLastChild(listAnak &LAnak, NodeChild nodeBaruChild)
{
    if (isEmptyAnak(LAnak))
    {
        LAnak.first = LAnak.last = nodeBaruChild;
    }
    else
    {
        nodeBaruChild->prev = LAnak.last;
        LAnak.last->next = nodeBaruChild;
        LAnak.last = nodeBaruChild;
    }
    cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam urutan terakhir di list Anak!" << endl;
}

void insertAfterChild(listAnak &LAnak, NodeChild nodeBaruChild, NodeChild nodePrevChild)
{
    if (nodePrevChild == NULL)
    {
        cout << "Node Prev Parent tidak valid!" << endl;
    }
    else
    {
        if (nodePrevChild == LAnak.last)
        {
            insertLastChild(LAnak, nodeBaruChild);
            return;
        }
        else
        {
            nodeBaruChild->next = nodePrevChild->next;
            nodeBaruChild->prev = nodePrevChild;
            (nodePrevChild->next)->prev = nodeBaruChild;
            nodePrevChild->next = nodeBaruChild;
            cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam list anak setelah node child " << nodePrevChild->isidata.namaMakanan << endl;
        }
    }
}

void deleteFirstChild(listAnak &LAnak)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List anak kosong!" << endl;
    }
    else
    {
        NodeChild nodeHapus = LAnak.first;
        if (LAnak.first == LAnak.last)
        { // KASUS KHUSUS 1 ELEMEN
            LAnak.first = NULL;
            LAnak.last = NULL;
        }
        else
        {
            LAnak.first = LAnak.first->next;
            LAnak.first->prev = NULL;
            nodeHapus->next = NULL;
        }
        dealokasiNodeChild(nodeHapus);
        cout << "Node pertama list anak berhasil dihapus!" << endl;
    }
}

void deleteLastChild(listAnak &LAnak)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List anak kosong!" << endl;
    }
    else
    {
        NodeChild nodeHapus = LAnak.last;
        if (LAnak.first == LAnak.last)
        {
            LAnak.first = NULL;
            LAnak.last = NULL;
        }
        else
        {
            LAnak.last = LAnak.last->prev;
            nodeHapus->prev = NULL;
            LAnak.last->next = NULL;
        }
        dealokasiNodeChild(nodeHapus);
        cout << "Node terakhir list anak berhasil dihapus!" << endl;
    }
}

void deleteAfterChild(listAnak &LAnak, NodeChild nodePrev)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        if (nodePrev != NULL && nodePrev->next != NULL)
        {
            NodeChild nodeHapus = nodePrev->next;
            nodePrev->next = nodeHapus->next;
            if (nodeHapus->next != NULL)
            {
                (nodeHapus->next)->prev = nodePrev;
            }
            else
            {
                LAnak.last = nodePrev;
            }
            nodeHapus->next = NULL;
            dealokasiNodeChild(nodeHapus);
            cout << "Node child setelah node " << nodePrev->isidata.namaMakanan << " berhasil dihapus!" << endl;
        }
        else
        {
            cout << "Node prev tidak valid!" << endl;
        }
    }
}

void findChildByID(listInduk &LInduk, string IDCari)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int indexParent = 1;
        int ketemu = false;
        while (nodeBantuParent != NULL)
        {
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            int indexChild = 1;
            while (nodeBantuChild != NULL)
            {
                if (nodeBantuChild->isidata.idMakanan == IDCari)
                {
                    cout << "Data ID child ditemukan pada list anak dari node parent " << nodeBantuParent->isidata.namaKategori << " pada posisi ke-" << indexChild << "!" << endl;
                    cout << "--- Data Child ---" << endl;
                    cout << "ID Child : " << nodeBantuChild->isidata.idMakanan << endl;
                    cout << "Posisi dalam list anak : posisi ke-" << indexChild << endl;
                    cout << "Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                    cout << "Harga : " << nodeBantuChild->isidata.harga << endl;
                    cout << "---------------------------" << endl;
                    cout << "--- Data Parent ---" << endl;
                    cout << "ID Parent : " << nodeBantuParent->isidata.idKategori << endl;
                    cout << "Posisi dalam list induk : posisi ke-" << indexParent << endl;
                    cout << "Nama kategori : " << nodeBantuParent->isidata.namaKategori << endl;
                    ketemu = true;
                    break;
                }
                else
                {
                    nodeBantuChild = nodeBantuChild->next;
                    indexChild++;
                }
            }
            if (ketemu)
            {
                break;
            }
            else
            {
                nodeBantuParent = nodeBantuParent->next;
                indexParent++;
            }
        }
        if (!ketemu)
        {
            cout << "Data ID child tidak ditemukan didalam list anak!" << endl;
        }
    }
}

void updateDataChildByID(listInduk &LInduk, string IDCari, string newNamaMakanan, float newHarga)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        bool ketemu = false;
        // Loop Parent (karena child ada di dalam parent)
        while (nodeBantuParent != NULL)
        {
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            // Loop Child
            while (nodeBantuChild != NULL)
            {
                if (nodeBantuChild->isidata.idMakanan == IDCari)
                {
                    // Proses Update
                    nodeBantuChild->isidata.namaMakanan = newNamaMakanan;
                    nodeBantuChild->isidata.harga = newHarga;
                    cout << "Update Child Berhasil!" << endl;
                    cout << "Lokasi : Ada di dalam Parent " << nodeBantuParent->isidata.namaKategori << endl;
                    cout << "Node child dengan ID " << IDCari << " berhasil diupdate menjadi : " << endl;
                    cout << "Nama Makanan Baru  : " << newNamaMakanan << endl;
                    cout << "Harga Baru : " << newHarga << endl;
                    ketemu = true;
                    break; // Break loop child
                }
                else
                {
                    nodeBantuChild = nodeBantuChild->next;
                }
            }
            if (ketemu)
            {
                break; // Break loop parent jika sudah ketemu di dalam
            }
            else
            {
                nodeBantuParent = nodeBantuParent->next;
            }
        }
        if (!ketemu)
        {
            cout << "Child dengan ID " << IDCari << " tidak ditemukan di parent manapun." << endl;
        }
    }
}

// operasi print
void printStrukturMLL(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk))
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int indexParent = 1;
        while (nodeBantuParent != NULL)
        {
            cout << "=== Parent " << indexParent << " ===" << endl;
            cout << "ID Kategori : " << nodeBantuParent->isidata.idKategori << endl;
            cout << "Nama Kategori : " << nodeBantuParent->isidata.namaKategori << endl;

            // print list anak dari node parentnya
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            if (nodeBantuChild == NULL)
            {
                cout << "  (tidak ada child)" << endl;
            }
            else
            {
                int indexChild = 1;
                while (nodeBantuChild != NULL)
                {
                    cout << "  - Child " << indexChild << " :" << endl;
                    cout << "      ID Makanan : " << nodeBantuChild->isidata.idMakanan << endl;
                    cout << "      Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                    cout << "      Harga : " << nodeBantuChild->isidata.harga << endl;
                    nodeBantuChild = nodeBantuChild->next;
                    indexChild++;
                }
            }
            cout << "---------------------------" << endl;
            nodeBantuParent = nodeBantuParent->next;
            indexParent++;
        }
    }
}

void printListInduk(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk))
    {
        cout << "List induk Kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int index = 1;
        while (nodeBantuParent != NULL)
        {
            cout << "=== Parent " << index << " ===" << endl;
            cout << "ID Kategori : " << nodeBantuParent->isidata.idKategori << endl;
            cout << "Nama Kategori : " << nodeBantuParent->isidata.namaKategori << endl;
            cout << "---------------------------" << endl;
            nodeBantuParent = nodeBantuParent->next;
            index++;
        }
    }
}

void printListAnak(listInduk &LInduk, NodeParent nodeInduk)
{
    if (isEmptyInduk(LInduk) == true || nodeInduk == NULL)
    {
        cout << "List induk kosong atau node induk tidak valid!" << endl;
    }
    else
    {
        NodeChild nodeBantuChild = nodeInduk->L_Anak.first;
        if (nodeBantuChild == NULL)
        {
            cout << "node parent " << nodeInduk->isidata.namaKategori << " tidak memiliki list anak!" << endl;
        }
        else
        {
            cout << "=== List Anak Node Parent " << nodeInduk->isidata.namaKategori << " ===" << endl;
            int index = 1;
            while (nodeBantuChild != NULL)
            {
                cout << "Child " << index << " :" << endl;
                cout << "ID Makanan : " << nodeBantuChild->isidata.idMakanan << endl;
                cout << "Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                cout << "Harga : " << nodeBantuChild->isidata.harga << endl;
                cout << "---------------------------" << endl;
                nodeBantuChild = nodeBantuChild->next;
                index++;
            }
        }
    }
}

// operasi hapus list
void hapusListInduk(listInduk &LInduk)
{
    NodeParent nodeBantu = LInduk.first;
    while (nodeBantu != NULL)
    {
        NodeParent nodeHapus = nodeBantu;
        nodeBantu = nodeBantu->next;
        // panggil prosedur hapusListAnak() untuk menghapus child-child nya
        hapusListAnak(nodeHapus->L_Anak);
        dealokasiNodeParent(nodeHapus);
    }
    LInduk.first = LInduk.last = NULL;
}

void hapusListAnak(listAnak &LAnak)
{
    NodeChild nodeBantu = LAnak.first;
    while (nodeBantu != NULL)
    {
        NodeChild nodeHapus = nodeBantu;
        nodeBantu = nodeBantu->next;
        dealokasiNodeChild(nodeHapus);
    }
    LAnak.first = LAnak.last = NULL;
}
```

### main.cpp

```C++
#include "mll.h"
#include <iostream>

using namespace std;

int main()
{
    // 1. Inisialisasi List
    listInduk L;Q
    createListInduk(L);
    cout << "=== MENU RESTORAN DIBUAT ===" << endl
         << endl;

    // 2. Membuat Data Parent (Kategori Makanan)
    // Kita simpan pointer-nya agar mudah memasukkan anak nanti
    NodeParent Kat1 = alokasiNodeParent("K01", "Makanan Berat");
    insertFirstParent(L, Kat1);

    NodeParent Kat2 = alokasiNodeParent("K02", "Minuman");
    insertAfterParent(L, Kat2, Kat1);

    NodeParent Kat3 = alokasiNodeParent("K03", "Dessert");
    insertLastParent(L, Kat3);

    cout << endl;

    // 3. Memasukkan Data Child (Menu Makanan) ke Kategori Tertentu

    // --> Isi Kategori Makanan Berat (K01)
    NodeChild Mkn1 = alokasiNodeChild("M01", "Nasi Goreng Spesial", 25000);
    insertFirstChild(Kat1->L_Anak, Mkn1);

    NodeChild Mkn2 = alokasiNodeChild("M02", "Ayam Bakar Madu", 30000);
    insertLastChild(Kat1->L_Anak, Mkn2);

    // --> Isi Kategori Minuman (K02)
    NodeChild Min1 = alokasiNodeChild("D01", "Es Teh Manis", 5000);
    insertLastChild(Kat2->L_Anak, Min1);

    NodeChild Min2 = alokasiNodeChild("D02", "Jus Alpukat", 15000);
    insertFirstChild(Kat2->L_Anak, Min2);

    // --> Isi Kategori Dessert (K03)
    NodeChild Des1 = alokasiNodeChild("S01", "Puding Coklat", 10000);
    insertLastChild(Kat3->L_Anak, Des1);
    cout << endl;

    cout << "=== TAMPILAN AWAL MENU ===" << endl;
    printStrukturMLL(L);
    cout << endl;

    // 4. Test Pencarian (Find)
    cout << "=== TEST PENCARIAN ===" << endl;
    findParentByID(L, "K02"); // Cari Kategori Minuman
    cout << "---------------------------" << endl;
    findChildByID(L, "M01"); // Cari Nasi Goreng
    cout << "---------------------------" << endl;
    findChildByID(L, "X99"); // Cari data ngawur (harus not found)
    cout << "---------------------------" << endl;
    cout << endl;

    // 5. Test Update Data
    cout << "=== TEST UPDATE ===" << endl;
    // Update Nama Kategori (Parent)
    // Mengubah "Dessert" menjadi "Makanan Penutup"
    updateDataParentByID(L, "K03", "Makanan Penutup");
    cout << "---------------------------" << endl;

    // Update Data Makanan (Child)
    // Mengubah "Nasi Goreng Spesial" jadi "Nasgor Gila", harga naik jadi 28000
    updateDataChildByID(L, "M01", "Nasgor Gila", 28000);
    cout << "---------------------------" << endl;

    cout << "\n=== SETELAH UPDATE ===" << endl;
    // Kita cek apakah data berubah
    printListInduk(L); // Cek nama kategori saja
    cout << endl;
    printListAnak(L, Kat1); // Cek list anak di kategori 1
    cout << endl;

    // 6. Test Penghapusan (Delete)
    cout << "=== TEST DELETE ===" << endl;

    // Hapus Child: Hapus Jus Alpukat (D02) dari Minuman
    cout << "> Menghapus Child D02..." << endl;
    deleteFirstChild(Kat2->L_Anak);

    // Hapus Parent: Hapus Kategori Dessert/Makanan Penutup (K03)
    // DeleteLastParent akan menghapus elemen terakhir (K03)
    cout << "> Menghapus Parent Terakhir (K03)..." << endl;
    deleteLastParent(L);

    cout << "\n=== TAMPILAN AKHIR MENU ===" << endl;
    printStrukturMLL(L);

    return 0;
}
```
kesimpulan Program ini menerapkan konsep Multi Linked List (MLL) menggunakan bahasa C++ untuk mengelola data kategori makanan dan daftar menu makanan pada sebuah restoran. Program memiliki fitur penambahan data (insert), pencarian data (find), perubahan data (update), penghapusan data (delete), serta menampilkan seluruh data (print). Dengan struktur parent dan child yang saling terhubung menggunakan pointer next dan prev, data dapat dikelola secara lebih terstruktur dan fleksibel. Dari program ini, dapat dipahami bagaimana konsep Multi Linked List digunakan untuk menghubungkan beberapa data dalam satu struktur yang saling berkaitan.

## Unguided 

### 1. 

### multilist.h

```C++

#ifndef MULTILIST_H_INCLUDED
#define MULTILIST_H_INCLUDED

#include <iostream>
using namespace std;

#define Nil NULL

typedef int infotypeanak;
typedef int infotypeinduk;
typedef struct elemen_list_induk *address;
typedef struct elemen_list_anak *address_anak;

struct elemen_list_anak {
    infotypeanak info;
    address_anak next;
    address_anak prev;
};

struct listanak {
    address_anak first;
    address_anak last;
};

struct elemen_list_induk {
    infotypeinduk info;
    listanak lanak;
    address next;
    address prev;
};

struct listinduk {
    address first;
    address last;
};

typedef listinduk list;
bool ListEmpty(listinduk L);
bool ListEmptyAnak(listanak L);

void CreateList(listinduk &L);
void CreateListAnak(listanak &L);

address alokasi(infotypeinduk P);
address_anak alokasiAnak(infotypeanak P);
void dealokasi(address P);
void dealokasiAnak(address_anak P);
address findElm(listinduk L, infotypeinduk X);
address_anak findElm(listanak Lanak, infotypeanak X);

bool fFindElm(listinduk L, address P);
bool fFindElmanak(listanak Lanak, address_anak P);

address findBefore(listinduk L, address P);
address_anak findBeforeAnak(
    listanak Lanak, infotypeinduk X, address_anak P
);

void insertFirst(listinduk &L, address P);
void insertAfter(listinduk &L, address P, address Prec);
void insertLast(listinduk &L, address P);
void insertFirstAnak(listanak &L, address_anak P);
void insertAfterAnak(
    listanak &L, address_anak P, address_anak Prec
);
void insertLastAnak(listanak &L, address_anak P);
void delFirst(listinduk &L, address &P);
void delLast(listinduk &L, address &P);
void delAfter(listinduk &L, address &P, address Prec);
void delP(listinduk &L, infotypeinduk X);

void delFirstAnak(listanak &L, address_anak &P);
void delLastAnak(listanak &L, address_anak &P);
void delAfterAnak(
    listanak &L, address_anak &P, address_anak Prec
);

void delPAnak(listanak &L, infotypeanak X);
void printInfo(list L);
int nbList(list L);
void printInfoAnak(listanak Lanak);
int nbListAnak(listanak Lanak);
void delAll(listinduk &L);

#endif
```

### multilist.cpp
```C++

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
```

### main.cpp
```C++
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
```
### Output Unguided 1 :

##### Output 1
![Screenshot Output Unguided 1_1](https://github.com/mahardhikaputra469-dotcom/Mahardhika_Putra_Azlian/blob/main/laprak%2011/ungided%201/ungiuded%201%20output.png)


penjelasan unguided 1 Berdasarkan implementasi program, Multi Linked List digunakan untuk mengelola data induk yang memiliki beberapa data anak. Program ini menerapkan operasi insert, delete, pencarian, perhitungan jumlah elemen, dan penghapusan seluruh data menggunakan pointer. Dengan demikian, pengelolaan data induk dan anak menjadi lebih terstruktur.

### 2. 

### circularist.h

```C++

#ifndef CIRCULARIST_H
#define CIRCULARIST_H

#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

struct infotype {
    string nama;
    string nim;
    char jenis_kelamin;
    float ipk;
};

typedef struct ElmList *address;

struct ElmList {
    infotype info;
    address next;
    address prev;
};

struct List {
    address First;
};

void CreateList(List &L);
address alokasi(infotype x);
void dealokasi(address &P);

void insertFirst(List &L, address P);
void insertAfter(List &L, address Prec, address P);
void insertLast(List &L, address P);

void deleteFirst(List &L, address &P);
void deleteAfter(List &L, address Prec, address &P);
void deleteLast(List &L, address &P);

address findElm(List L, infotype x);
void printInfo(List L);
address createData(string nama, string nim, char jenis_kelamin, float ipk);

#endif
```

### circularist.cpp
```C++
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

```

### main.cpp
```C++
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

```
### Output Unguided 2 :

##### Output 1
![Screenshot Output Unguided 2_1](https://github.com/mahardhikaputra469-dotcom/Mahardhika_Putra_Azlian/blob/main/laprak%2011/ungided%202/ungiuded%202(2)%20output.png)

##### Output 2
![Screenshot Output Unguided 2_2](https://github.com/mahardhikaputra469-dotcom/Mahardhika_Putra_Azlian/blob/main/laprak%2011/ungided%202/ungiuded%202(1)%20output%20.png)


penjelasan unguided 2 Berdasarkan implementasi program, Circular Doubly Linked List merupakan struktur data yang menghubungkan setiap elemen melalui pointer next dan prev secara dua arah dan melingkar. Program ini menerapkan operasi insert, delete, pencarian berdasarkan NIM, dan menampilkan data mahasiswa. Dengan demikian, pengelolaan data dapat dilakukan secara lebih fleksibel.

## Kesimpulan
Berdasarkan kedua latihan tersebut, dapat disimpulkan bahwa Multi Linked List dan Circular Doubly Linked List merupakan struktur data yang digunakan untuk mengelola kumpulan elemen menggunakan pointer. Multi Linked List memungkinkan satu elemen induk memiliki beberapa elemen anak, sedangkan Circular Doubly Linked List memungkinkan setiap elemen terhubung dua arah melalui pointer next dan prev serta membentuk hubungan melingkar. Kedua struktur data mendukung operasi insert, delete, pencarian, dan penampilan data sehingga pengelolaan data menjadi lebih terstruktur dan fleksibel.

## Referensi
[1] Kristanto, A. (2009). Struktur Data dengan C++. Yogyakarta: Graha Ilmu. 
2009<br>
[2] Kadir, A. (2013). Teori dan Aplikasi Struktur Data Menggunakan C++. Yogyakarta: Andi. 
2013<br>
[3] Setyobudhi, C. T. (2023). Buku Ajar Pemrograman Struktur Data. Mega Press Nusantara. 
Sekolah Tinggi Teknologi Industri Padang<br>
[4] Tim Dosen Struktur Data. (2023). Buku Ajar Struktur Data. Universitas AMIKOM Yogyakarta.<br>
