#ifndef MLL_H
#define MLL_H

#include <iostream>
#include <string>
using namespace std;

/* ==============================================================
   TUGAS BESAR STRUKTUR DATA - TOPIK 11 (MLL-02, N to M)
   Travel Agency and Tourist Destination Management System

   List Parent : Paket Wisata -> Doubly Linked List, insert last
   List Child  : Destinasi    -> Singly Linked List, insert first
   List Relasi : Relasi       -> Singly Linked List, insert last
   BST         : Paket wisata diurutkan berdasarkan harga
   ============================================================== */


/* ---------------- LIST PARENT : PAKET WISATA ---------------- */

struct infoPaket {
    string id;      // contoh: PK01
    string nama;    // contoh: Jogja Royal Signature
    int durasi;     // lama perjalanan (hari)
    int harga;      // harga per orang (rupiah)
};

typedef struct elmPaket *adrPaket;

struct elmPaket {
    infoPaket info;
    adrPaket next;
    adrPaket prev;
};

struct ListPaket {
    adrPaket first;
    adrPaket last;
};


/* ---------------- LIST CHILD : DESTINASI ---------------- */

struct infoDestinasi {
    string id;      // contoh: DS01
    string nama;    // contoh: Candi Prambanan
    string lokasi;  // contoh: Sleman
};

typedef struct elmDestinasi *adrDestinasi;

struct elmDestinasi {
    infoDestinasi info;
    adrDestinasi next;
};

struct ListDestinasi {
    adrDestinasi first;
};


/* ---------------- LIST RELASI ---------------- */

typedef struct elmRelasi *adrRelasi;

struct elmRelasi {
    adrPaket paket;          // menunjuk ke elemen list paket (parent)
    adrDestinasi destinasi;  // menunjuk ke elemen list destinasi (child)
    adrRelasi next;
};

struct ListRelasi {
    adrRelasi first;
};


/* ---------------- BST : PAKET BERDASARKAN HARGA ---------------- */

typedef struct nodeBST *adrBST;

struct nodeBST {
    adrPaket paket;  // menunjuk ke elemen list paket, key = paket->info.harga
    adrBST left;     // harga lebih kecil
    adrBST right;    // harga lebih besar atau sama
};


/* ======================= SUBPROGRAM PAKET ======================= */

void createListPaket(ListPaket &L);
/* I.S. -
   F.S. Terbentuk list paket kosong (first dan last = NULL) */

adrPaket alokasiPaket(string id, string nama, int durasi, int harga);
/* I.S. Data paket terdefinisi
   F.S. Mengembalikan alamat elemen paket baru berisi data tersebut */

void insertLastPaket(ListPaket &L, adrPaket P);
/* I.S. List L terdefinisi (boleh kosong), P sudah dialokasi
   F.S. P menjadi elemen terakhir list L */

void deleteFirstPaket(ListPaket &L, adrPaket &P);
/* I.S. List L tidak kosong
   F.S. Elemen pertama L dilepas dari list dan disimpan di P */

void deleteLastPaket(ListPaket &L, adrPaket &P);
/* I.S. List L tidak kosong
   F.S. Elemen terakhir L dilepas dari list dan disimpan di P */

void deleteAfterPaket(ListPaket &L, adrPaket prec, adrPaket &P);
/* I.S. prec ada di L dan prec->next tidak NULL
   F.S. Elemen setelah prec dilepas dari list dan disimpan di P */

adrPaket findPaket(ListPaket L, string id);
/* I.S. List L terdefinisi (boleh kosong)
   F.S. Mengembalikan alamat paket dengan kode id, NULL jika tidak ada */

void printPaket(adrPaket P);
/* I.S. P tidak NULL
   F.S. Data paket P tampil di layar dalam satu baris */

void showPaket(ListPaket L);
/* I.S. List L terdefinisi (boleh kosong)
   F.S. Semua paket di L tampil dari first sampai last */


/* ===================== SUBPROGRAM DESTINASI ===================== */

void createListDestinasi(ListDestinasi &L);
/* I.S. -
   F.S. Terbentuk list destinasi kosong (first = NULL) */

adrDestinasi alokasiDestinasi(string id, string nama, string lokasi);
/* I.S. Data destinasi terdefinisi
   F.S. Mengembalikan alamat elemen destinasi baru berisi data tersebut */

void insertFirstDestinasi(ListDestinasi &L, adrDestinasi D);
/* I.S. List L terdefinisi (boleh kosong), D sudah dialokasi
   F.S. D menjadi elemen pertama list L */

adrDestinasi findDestinasi(ListDestinasi L, string id);
/* I.S. List L terdefinisi (boleh kosong)
   F.S. Mengembalikan alamat destinasi dengan kode id, NULL jika tidak ada */

void printDestinasi(adrDestinasi D);
/* I.S. D tidak NULL
   F.S. Data destinasi D tampil di layar dalam satu baris */

void showDestinasi(ListDestinasi L);
/* I.S. List L terdefinisi (boleh kosong)
   F.S. Semua destinasi di L tampil dari first sampai elemen terakhir */

void deleteFirstDestinasi(ListDestinasi &L, adrDestinasi &D);
/* I.S. List L tidak kosong
   F.S. Elemen pertama L dilepas dari list dan disimpan di D */

void deleteAfterDestinasi(adrDestinasi prec, adrDestinasi &D);
/* I.S. prec tidak NULL dan prec->next tidak NULL
   F.S. Elemen setelah prec dilepas dari list dan disimpan di D */


/* ====================== SUBPROGRAM RELASI ====================== */

void createListRelasi(ListRelasi &L);
/* I.S. -
   F.S. Terbentuk list relasi kosong (first = NULL) */

adrRelasi alokasiRelasi(adrPaket P, adrDestinasi D);
/* I.S. P dan D tidak NULL
   F.S. Mengembalikan alamat elemen relasi baru yang menunjuk P dan D */

void insertLastRelasi(ListRelasi &L, adrRelasi R);
/* I.S. List L terdefinisi (boleh kosong), R sudah dialokasi
   F.S. R menjadi elemen terakhir list L */

void deleteFirstRelasi(ListRelasi &L, adrRelasi &R);
/* I.S. List L tidak kosong
   F.S. Elemen pertama L dilepas dari list dan disimpan di R */

void deleteAfterRelasi(adrRelasi prec, adrRelasi &R);
/* I.S. prec tidak NULL dan prec->next tidak NULL
   F.S. Elemen setelah prec dilepas dari list dan disimpan di R */

adrRelasi findRelasi(ListRelasi L, adrPaket P, adrDestinasi D);
/* I.S. List L terdefinisi (boleh kosong)
   F.S. Mengembalikan alamat relasi antara P dan D, NULL jika belum ada */

void showDestinasiDariPaket(ListRelasi L, adrPaket P);
/* I.S. List L terdefinisi, P tidak NULL
   F.S. Semua destinasi yang terhubung dengan paket P tampil di layar */

void showSemuaPaketDanDestinasi(ListPaket LP, ListRelasi LR);
/* I.S. LP dan LR terdefinisi (boleh kosong)
   F.S. Setiap paket tampil beserta daftar destinasinya */

void hapusRelasiPaket(ListRelasi &L, adrPaket P);
/* I.S. List L terdefinisi, P tidak NULL
   F.S. Semua relasi milik paket P terhapus dari L */

void hapusPaket(ListPaket &LP, ListRelasi &LR, adrPaket P);
/* I.S. P adalah elemen di LP
   F.S. Semua relasi milik P terhapus dari LR, lalu P terhapus dari LP */

void showPaketDariDestinasi(ListRelasi L, adrDestinasi D);
/* I.S. List L terdefinisi, D tidak NULL
   F.S. Semua paket yang mengunjungi destinasi D tampil di layar */

void hapusRelasiDestinasi(ListRelasi &L, adrDestinasi D);
/* I.S. List L terdefinisi, D tidak NULL
   F.S. Semua relasi yang menunjuk destinasi D terhapus dari L */

void hapusDestinasi(ListDestinasi &LD, ListRelasi &LR, adrDestinasi D);
/* I.S. D adalah elemen di LD
   F.S. Semua relasi yang menunjuk D terhapus dari LR, lalu D terhapus dari LD */


/* ====================== SUBPROGRAM SEARCHING ====================== */

string hurufKecil(string s);
/* I.S. s terdefinisi
   F.S. Mengembalikan s dengan semua huruf besar diubah jadi huruf kecil */

bool mengandung(string teks, string kata);
/* I.S. teks dan kata terdefinisi
   F.S. Mengembalikan true jika kata ada di dalam teks (tidak peduli besar kecil huruf) */

void cariPaket(ListPaket LP, ListRelasi LR, string kata);
/* I.S. LP dan LR terdefinisi, kata adalah kata kunci
   F.S. Semua paket yang namanya mengandung kata tampil beserta destinasinya */

void cariDestinasi(ListDestinasi LD, ListRelasi LR, string kata);
/* I.S. LD dan LR terdefinisi, kata adalah kata kunci
   F.S. Semua destinasi yang nama/lokasinya mengandung kata tampil
        beserta paket yang mengunjunginya */

/* ======================= SUBPROGRAM BST ======================= */

adrBST alokasiBST(adrPaket P);
/* I.S. P tidak NULL
   F.S. Mengembalikan alamat node BST baru yang menunjuk P, left dan right = NULL */

void insertBST(adrBST &root, adrBST N);
/* I.S. root terdefinisi (boleh NULL), N sudah dialokasi
   F.S. N masuk ke BST: harga lebih kecil ke kiri, lebih besar atau sama ke kanan */

void buatBSTHarga(ListPaket L, adrBST &root);
/* I.S. L terdefinisi (boleh kosong), root = NULL
   F.S. root berisi BST dari semua paket di L dengan key harga */

void inorderBST(adrBST root, int &nomor);
/* I.S. root terdefinisi (boleh NULL), nomor = 0
   F.S. Paket tampil urut dari harga termurah sampai termahal */

void cariBudgetBST(adrBST root, int budget, int &jumlah);
/* I.S. root terdefinisi (boleh NULL), jumlah = 0
   F.S. Paket dengan harga <= budget tampil urut dari termurah,
        jumlah berisi banyaknya paket yang tampil */

void hapusBST(adrBST &root);
/* I.S. root terdefinisi (boleh NULL)
   F.S. Semua node BST didealokasi dan root = NULL
        (data paket di list paket tidak ikut terhapus) */

#endif
