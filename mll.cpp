#include "mll.h"

/* ======================= PAKET WISATA ======================= */

void createListPaket(ListPaket &L) {
    L.first = NULL;
    L.last = NULL;
}

adrPaket alokasiPaket(string id, string nama, int durasi, int harga) {
    adrPaket P = new elmPaket;
    P->info.id = id;
    P->info.nama = nama;
    P->info.durasi = durasi;
    P->info.harga = harga;
    P->next = NULL;
    P->prev = NULL;
    return P;
}

void insertLastPaket(ListPaket &L, adrPaket P) {
    if (L.first == NULL) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

void deleteFirstPaket(ListPaket &L, adrPaket &P) {
    P = L.first;
    if (L.first == L.last) {
        L.first = NULL;
        L.last = NULL;
    } else {
        L.first = P->next;
        L.first->prev = NULL;
        P->next = NULL;
    }
}

void deleteLastPaket(ListPaket &L, adrPaket &P) {
    P = L.last;
    if (L.first == L.last) {
        L.first = NULL;
        L.last = NULL;
    } else {
        L.last = P->prev;
        L.last->next = NULL;
        P->prev = NULL;
    }
}

void deleteAfterPaket(ListPaket &L, adrPaket prec, adrPaket &P) {
    P = prec->next;
    prec->next = P->next;
    if (P->next != NULL) {
        P->next->prev = prec;
    } else {
        L.last = prec;
    }
    P->next = NULL;
    P->prev = NULL;
}

adrPaket findPaket(ListPaket L, string id) {
    adrPaket P = L.first;
    while (P != NULL && P->info.id != id) {
        P = P->next;
    }
    return P;
}

void printPaket(adrPaket P) {
    cout << "[" << P->info.id << "] " << P->info.nama
         << " | " << P->info.durasi << " hari"
         << " | Rp " << P->info.harga << endl;
}

void showPaket(ListPaket L) {
    adrPaket P = L.first;
    if (P == NULL) {
        cout << "Belum ada paket wisata." << endl;
    }
    while (P != NULL) {
        printPaket(P);
        P = P->next;
    }
}


/* ======================= DESTINASI ======================= */

void createListDestinasi(ListDestinasi &L) {
    L.first = NULL;
}

adrDestinasi alokasiDestinasi(string id, string nama, string lokasi) {
    adrDestinasi D = new elmDestinasi;
    D->info.id = id;
    D->info.nama = nama;
    D->info.lokasi = lokasi;
    D->next = NULL;
    return D;
}

void insertFirstDestinasi(ListDestinasi &L, adrDestinasi D) {
    D->next = L.first;
    L.first = D;
}

adrDestinasi findDestinasi(ListDestinasi L, string id) {
    adrDestinasi D = L.first;
    while (D != NULL && D->info.id != id) {
        D = D->next;
    }
    return D;
}

void printDestinasi(adrDestinasi D) {
    cout << "[" << D->info.id << "] " << D->info.nama
         << " (" << D->info.lokasi << ")" << endl;
}

void showDestinasi(ListDestinasi L) {
    adrDestinasi D = L.first;
    if (D == NULL) {
        cout << "Belum ada destinasi." << endl;
    }
    while (D != NULL) {
        printDestinasi(D);
        D = D->next;
    }
}


void deleteFirstDestinasi(ListDestinasi &L, adrDestinasi &D) {
    D = L.first;
    L.first = D->next;
    D->next = NULL;
}

void deleteAfterDestinasi(adrDestinasi prec, adrDestinasi &D) {
    D = prec->next;
    prec->next = D->next;
    D->next = NULL;
}


/* ======================= RELASI ======================= */

void createListRelasi(ListRelasi &L) {
    L.first = NULL;
}

adrRelasi alokasiRelasi(adrPaket P, adrDestinasi D) {
    adrRelasi R = new elmRelasi;
    R->paket = P;
    R->destinasi = D;
    R->next = NULL;
    return R;
}

void insertLastRelasi(ListRelasi &L, adrRelasi R) {
    if (L.first == NULL) {
        L.first = R;
    } else {
        adrRelasi Q = L.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = R;
    }
}

void deleteFirstRelasi(ListRelasi &L, adrRelasi &R) {
    R = L.first;
    L.first = R->next;
    R->next = NULL;
}

void deleteAfterRelasi(adrRelasi prec, adrRelasi &R) {
    R = prec->next;
    prec->next = R->next;
    R->next = NULL;
}

adrRelasi findRelasi(ListRelasi L, adrPaket P, adrDestinasi D) {
    adrRelasi R = L.first;
    while (R != NULL && (R->paket != P || R->destinasi != D)) {
        R = R->next;
    }
    return R;
}

void showDestinasiDariPaket(ListRelasi L, adrPaket P) {
    adrRelasi R = L.first;
    int nomor = 0;
    while (R != NULL) {
        if (R->paket == P) {
            nomor++;
            cout << "   " << nomor << ". ";
            printDestinasi(R->destinasi);
        }
        R = R->next;
    }
    if (nomor == 0) {
        cout << "   (belum ada destinasi)" << endl;
    }
}

void showSemuaPaketDanDestinasi(ListPaket LP, ListRelasi LR) {
    adrPaket P = LP.first;
    if (P == NULL) {
        cout << "Belum ada paket wisata." << endl;
    }
    while (P != NULL) {
        printPaket(P);
        showDestinasiDariPaket(LR, P);
        cout << endl;
        P = P->next;
    }
}

void hapusRelasiPaket(ListRelasi &L, adrPaket P) {
    adrRelasi R;

    // 1. selama relasi paling depan milik P, hapus dengan delete first
    while (L.first != NULL && L.first->paket == P) {
        deleteFirstRelasi(L, R);
        delete R;
    }

    // 2. cek elemen sesudah prec, kalau milik P hapus dengan delete after
    adrRelasi prec = L.first;
    while (prec != NULL && prec->next != NULL) {
        if (prec->next->paket == P) {
            deleteAfterRelasi(prec, R);
            delete R;
        } else {
            prec = prec->next;
        }
    }
}

void hapusPaket(ListPaket &LP, ListRelasi &LR, adrPaket P) {
    adrPaket hapus;

    // relasi dihapus dulu supaya tidak ada relasi yang menunjuk paket yang sudah dihapus
    hapusRelasiPaket(LR, P);

    if (P == LP.first) {
        deleteFirstPaket(LP, hapus);
    } else if (P == LP.last) {
        deleteLastPaket(LP, hapus);
    } else {
        deleteAfterPaket(LP, P->prev, hapus);
    }
    delete hapus;
}

void showPaketDariDestinasi(ListRelasi L, adrDestinasi D) {
    adrRelasi R = L.first;
    int nomor = 0;
    while (R != NULL) {
        if (R->destinasi == D) {
            nomor++;
            cout << "   " << nomor << ". ";
            printPaket(R->paket);
        }
        R = R->next;
    }
    if (nomor == 0) {
        cout << "   (belum masuk paket mana pun)" << endl;
    }
}

void hapusRelasiDestinasi(ListRelasi &L, adrDestinasi D) {
    adrRelasi R;

    // 1. selama relasi paling depan menunjuk D, hapus dengan delete first
    while (L.first != NULL && L.first->destinasi == D) {
        deleteFirstRelasi(L, R);
        delete R;
    }

    // 2. cek elemen sesudah prec, kalau menunjuk D hapus dengan delete after
    adrRelasi prec = L.first;
    while (prec != NULL && prec->next != NULL) {
        if (prec->next->destinasi == D) {
            deleteAfterRelasi(prec, R);
            delete R;
        } else {
            prec = prec->next;
        }
    }
}

void hapusDestinasi(ListDestinasi &LD, ListRelasi &LR, adrDestinasi D) {
    adrDestinasi hapus;

    // relasi dihapus dulu supaya tidak ada relasi yang menunjuk destinasi yang sudah dihapus
    hapusRelasiDestinasi(LR, D);

    if (D == LD.first) {
        deleteFirstDestinasi(LD, hapus);
    } else {
        // cari elemen sebelum D (list child adalah SLL, tidak punya prev)
        adrDestinasi prec = LD.first;
        while (prec->next != D) {
            prec = prec->next;
        }
        deleteAfterDestinasi(prec, hapus);
    }
    delete hapus;
}


/* ======================= SEARCHING ======================= */

string hurufKecil(string s) {
    int i = 0;
    while (i < (int) s.length()) {
        if (s[i] >= 'A' && s[i] <= 'Z') {
            s[i] = s[i] + ('a' - 'A');
        }
        i++;
    }
    return s;
}

bool mengandung(string teks, string kata) {
    return hurufKecil(teks).find(hurufKecil(kata)) != string::npos;
}

void cariPaket(ListPaket LP, ListRelasi LR, string kata) {
    adrPaket P = LP.first;
    int ketemu = 0;
    while (P != NULL) {
        if (mengandung(P->info.nama, kata)) {
            ketemu++;
            printPaket(P);
            showDestinasiDariPaket(LR, P);
            cout << endl;
        }
        P = P->next;
    }
    if (ketemu == 0) {
        cout << "Tidak ada paket dengan kata kunci \"" << kata << "\"." << endl;
    }
}

void cariDestinasi(ListDestinasi LD, ListRelasi LR, string kata) {
    adrDestinasi D = LD.first;
    int ketemu = 0;
    while (D != NULL) {
        if (mengandung(D->info.nama, kata) || mengandung(D->info.lokasi, kata)) {
            ketemu++;
            printDestinasi(D);
            cout << "   Masuk ke paket:" << endl;
            showPaketDariDestinasi(LR, D);
            cout << endl;
        }
        D = D->next;
    }
    if (ketemu == 0) {
        cout << "Tidak ada destinasi dengan kata kunci \"" << kata << "\"." << endl;
    }
}


/* ======================= BST HARGA PAKET ======================= */

adrBST alokasiBST(adrPaket P) {
    adrBST N = new nodeBST;
    N->paket = P;
    N->left = NULL;
    N->right = NULL;
    return N;
}

void insertBST(adrBST &root, adrBST N) {
    if (root == NULL) {
        root = N;
    } else if (N->paket->info.harga < root->paket->info.harga) {
        insertBST(root->left, N);
    } else {
        insertBST(root->right, N);
    }
}

void buatBSTHarga(ListPaket L, adrBST &root) {
    adrPaket P = L.first;
    while (P != NULL) {
        insertBST(root, alokasiBST(P));
        P = P->next;
    }
}

void inorderBST(adrBST root, int &nomor) {
    if (root != NULL) {
        inorderBST(root->left, nomor);
        nomor++;
        cout << nomor << ". ";
        printPaket(root->paket);
        inorderBST(root->right, nomor);
    }
}

void cariBudgetBST(adrBST root, int budget, int &jumlah) {
    if (root != NULL) {
        // subtree kiri selalu lebih murah, jadi selalu dicek
        cariBudgetBST(root->left, budget, jumlah);
        // subtree kanan hanya dicek kalau node ini masih masuk budget
        if (root->paket->info.harga <= budget) {
            jumlah++;
            cout << jumlah << ". ";
            printPaket(root->paket);
            cariBudgetBST(root->right, budget, jumlah);
        }
    }
}

void hapusBST(adrBST &root) {
    if (root != NULL) {
        hapusBST(root->left);
        hapusBST(root->right);
        delete root;
        root = NULL;
    }
}
