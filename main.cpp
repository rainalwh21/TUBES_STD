#include "mll.h"

void tampilMenu();
/* I.S. -
   F.S. Daftar menu tampil di layar */

void isiDataAwal(ListPaket &LP, ListDestinasi &LD, ListRelasi &LR);
/* I.S. LP, LD, dan LR masih kosong
   F.S. LP berisi 3 paket wisata Jogja, LD berisi 6 destinasi,
        dan LR berisi relasi antara paket dan destinasinya */


int main() {
    ListPaket LP;
    ListDestinasi LD;
    ListRelasi LR;
    adrPaket P;
    adrDestinasi D;
    adrBST root;
    int nomor, budget;
    string id, nama, lokasi, idPaket, idDestinasi;
    int durasi, harga;
    int pilihan = -1;

    createListPaket(LP);
    createListDestinasi(LD);
    createListRelasi(LR);
    isiDataAwal(LP, LD, LR);

    while (pilihan != 0) {
        tampilMenu();
        cin >> pilihan;
        if (cin.fail()) {           // kalau yang diketik bukan angka
            cin.clear();
            cin.ignore(1000, '\n');
            pilihan = -1;
        }
        cout << endl;

        if (pilihan == 1) {
            cout << "Kode paket    : ";
            cin >> id;
            if (findPaket(LP, id) != NULL) {
                cout << "Kode paket sudah dipakai." << endl;
            } else {
                cout << "Nama paket    : ";
                getline(cin >> ws, nama);
                cout << "Durasi (hari) : ";
                cin >> durasi;
                cout << "Harga (Rp)    : ";
                cin >> harga;
                insertLastPaket(LP, alokasiPaket(id, nama, durasi, harga));
                cout << "Paket berhasil ditambahkan." << endl;
            }

        } else if (pilihan == 2) {
            cout << "Kode destinasi : ";
            cin >> id;
            if (findDestinasi(LD, id) != NULL) {
                cout << "Kode destinasi sudah dipakai." << endl;
            } else {
                cout << "Nama destinasi : ";
                getline(cin >> ws, nama);
                cout << "Lokasi         : ";
                getline(cin >> ws, lokasi);
                insertFirstDestinasi(LD, alokasiDestinasi(id, nama, lokasi));
                cout << "Destinasi berhasil ditambahkan." << endl;
            }

        } else if (pilihan == 3) {
            showPaket(LP);
            cout << endl;
            showDestinasi(LD);
            cout << endl << "Kode paket     : ";
            cin >> idPaket;
            cout << "Kode destinasi : ";
            cin >> idDestinasi;
            P = findPaket(LP, idPaket);
            D = findDestinasi(LD, idDestinasi);
            if (P == NULL || D == NULL) {
                cout << "Paket atau destinasi tidak ditemukan." << endl;
            } else if (findRelasi(LR, P, D) != NULL) {
                cout << "Destinasi sudah ada di paket ini." << endl;
            } else {
                insertLastRelasi(LR, alokasiRelasi(P, D));
                cout << D->info.nama << " ditambahkan ke " << P->info.nama << "." << endl;
            }

        } else if (pilihan == 4) {
            showPaket(LP);

        } else if (pilihan == 5) {
            showDestinasi(LD);

        } else if (pilihan == 6) {
            int jumlahPaket = 0;
            int totalHarga = 0;
            showPaket(LP);
            cout << endl << "Ketik kode paket satu per satu, ketik 0 kalau sudah selesai." << endl;
            cout << "Kode paket: ";
            cin >> id;
            while (id != "0") {
                P = findPaket(LP, id);
                if (P == NULL) {
                    cout << "Paket tidak ditemukan." << endl;
                } else {
                    jumlahPaket++;
                    totalHarga = totalHarga + P->info.harga;
                    cout << endl;
                    printPaket(P);
                    cout << "Destinasi yang dikunjungi:" << endl;
                    showDestinasiDariPaket(LR, P);
                }
                cout << endl << "Kode paket: ";
                cin >> id;
            }
            cout << endl << "Jumlah paket dipilih : " << jumlahPaket << endl;
            cout << "Total harga          : Rp " << totalHarga << endl;

        } else if (pilihan == 7) {
            showSemuaPaketDanDestinasi(LP, LR);

        } else if (pilihan == 8) {
            cout << "Kode paket yang dihapus: ";
            cin >> id;
            P = findPaket(LP, id);
            if (P == NULL) {
                cout << "Paket tidak ditemukan." << endl;
            } else {
                cout << "Paket " << P->info.nama << " berhasil dihapus." << endl;
                hapusPaket(LP, LR, P);
            }

        } else if (pilihan == 9) {
            showDestinasi(LD);
            cout << endl << "Kode destinasi yang dihapus: ";
            cin >> id;
            D = findDestinasi(LD, id);
            if (D == NULL) {
                cout << "Destinasi tidak ditemukan." << endl;
            } else {
                cout << "Destinasi " << D->info.nama << " berhasil dihapus dari semua paket." << endl;
                hapusDestinasi(LD, LR, D);
            }

        } else if (pilihan == 10) {
            cout << "Kata kunci nama paket: ";
            getline(cin >> ws, nama);
            cout << endl;
            cariPaket(LP, LR, nama);

        } else if (pilihan == 11) {
            cout << "Kata kunci nama/lokasi destinasi: ";
            getline(cin >> ws, nama);
            cout << endl;
            cariDestinasi(LD, LR, nama);

        } else if (pilihan == 12) {
            root = NULL;
            nomor = 0;
            buatBSTHarga(LP, root);
            cout << "Paket urut dari harga termurah:" << endl;
            inorderBST(root, nomor);
            if (nomor == 0) {
                cout << "Belum ada paket wisata." << endl;
            }
            hapusBST(root);

        } else if (pilihan == 13) {
            cout << "Budget per orang (Rp): ";
            cin >> budget;
            root = NULL;
            nomor = 0;
            buatBSTHarga(LP, root);
            cout << endl << "Paket yang sesuai budget:" << endl;
            cariBudgetBST(root, budget, nomor);
            if (nomor == 0) {
                cout << "Tidak ada paket dengan harga di bawah budget tersebut." << endl;
            }
            hapusBST(root);

        } else if (pilihan != 0) {
            cout << "Menu tidak tersedia." << endl;
        }
        cout << endl;
    }

    cout << "Terima kasih!" << endl;
    return 0;
}


void tampilMenu() {
    cout << "=========================================" << endl;
    cout << "   TRAVEL AGENCY - PAKET WISATA JOGJA" << endl;
    cout << "=========================================" << endl;
    cout << "1. Tambah paket wisata" << endl;
    cout << "2. Tambah destinasi" << endl;
    cout << "3. Tambah destinasi ke dalam paket" << endl;
    cout << "4. Lihat semua paket wisata" << endl;
    cout << "5. Lihat semua destinasi" << endl;
    cout << "6. Pilih paket (bisa lebih dari 1)" << endl;
    cout << "7. Lihat semua paket beserta destinasinya" << endl;
    cout << "8. Hapus paket wisata" << endl;
    cout << "9. Hapus destinasi" << endl;
    cout << "10. Cari paket" << endl;
    cout << "11. Cari destinasi" << endl;
    cout << "12. Lihat paket urut harga (BST)" << endl;
    cout << "13. Cari paket sesuai budget (BST)" << endl;
    cout << "0. Keluar" << endl;
    cout << "Pilih menu: ";
}

void isiDataAwal(ListPaket &LP, ListDestinasi &LD, ListRelasi &LR) {
    // 3 paket wisata: murah, sedang, mahal
    adrPaket P1 = alokasiPaket("PK01", "Jogja Backpacker Escape", 2, 750000);
    adrPaket P2 = alokasiPaket("PK02", "Jogja Heritage Explorer", 3, 1850000);
    adrPaket P3 = alokasiPaket("PK03", "Jogja Royal Signature", 4, 4500000);
    insertLastPaket(LP, P1);
    insertLastPaket(LP, P2);
    insertLastPaket(LP, P3);

    // 6 destinasi populer di Yogyakarta dan sekitarnya
    adrDestinasi D1 = alokasiDestinasi("DS01", "Malioboro", "Kota Yogyakarta");
    adrDestinasi D2 = alokasiDestinasi("DS02", "Keraton Yogyakarta", "Kota Yogyakarta");
    adrDestinasi D3 = alokasiDestinasi("DS03", "Taman Sari", "Kota Yogyakarta");
    adrDestinasi D4 = alokasiDestinasi("DS04", "Pantai Parangtritis", "Bantul");
    adrDestinasi D5 = alokasiDestinasi("DS05", "Candi Prambanan", "Sleman");
    adrDestinasi D6 = alokasiDestinasi("DS06", "Candi Borobudur", "Magelang");
    // insert first: dimasukkan mulai dari DS06 agar urutan list menjadi DS01 s.d. DS06
    insertFirstDestinasi(LD, D6);
    insertFirstDestinasi(LD, D5);
    insertFirstDestinasi(LD, D4);
    insertFirstDestinasi(LD, D3);
    insertFirstDestinasi(LD, D2);
    insertFirstDestinasi(LD, D1);

    // Paket murah: wisata dalam kota
    insertLastRelasi(LR, alokasiRelasi(P1, D1));
    insertLastRelasi(LR, alokasiRelasi(P1, D2));
    insertLastRelasi(LR, alokasiRelasi(P1, D3));

    // Paket sedang: dalam kota + Prambanan + pantai
    insertLastRelasi(LR, alokasiRelasi(P2, D1));
    insertLastRelasi(LR, alokasiRelasi(P2, D2));
    insertLastRelasi(LR, alokasiRelasi(P2, D5));
    insertLastRelasi(LR, alokasiRelasi(P2, D4));

    // Paket mahal: semua destinasi, termasuk Borobudur
    insertLastRelasi(LR, alokasiRelasi(P3, D6));
    insertLastRelasi(LR, alokasiRelasi(P3, D5));
    insertLastRelasi(LR, alokasiRelasi(P3, D2));
    insertLastRelasi(LR, alokasiRelasi(P3, D3));
    insertLastRelasi(LR, alokasiRelasi(P3, D4));
    insertLastRelasi(LR, alokasiRelasi(P3, D1));
}
