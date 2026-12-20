# Travel Agency and Tourist Destination Management System

Tugas Besar Struktur Data - Topik 11 (MLL-02, N to M)
Kelompok 6 - Kelas IF-49-04

| Nama | NIM |
|---|---|
| Rainal Wibawa Hamara | 103012500086 |
| Magalih Raditya Notonegoro | 103012500277 |
| Septyan Muwahhid Mahmud | 103012500246 |

## Deskripsi

Program untuk mengelola paket wisata Jogja dan destinasi wisatanya menggunakan
Multi Linked List model MLL-02. Satu paket bisa berisi banyak destinasi dan satu
destinasi bisa masuk ke banyak paket. Selain itu, Binary Search Tree (BST) dipakai
untuk mengurutkan dan mencari paket berdasarkan harga.

| List | Isi | Jenis | Insert |
|---|---|---|---|
| Parent | Paket wisata | Doubly Linked List (first, last) | Insert last |
| Child | Destinasi | Singly Linked List (first) | Insert first |
| Relasi | Paket - Destinasi | Singly Linked List (first) | Insert last |
| BST | Paket (key = harga) | Binary Search Tree (root, left, right) | Kecil ke kiri, besar/sama ke kanan |

## File

- `mll.h` : struct dan deklarasi subprogram (beserta I.S. dan F.S.)
- `mll.cpp` : implementasi subprogram
- `main.cpp` : menu dan data awal

## Fitur

1. Tambah paket wisata
2. Tambah destinasi
3. Tambah destinasi ke dalam paket
4. Lihat semua paket wisata
5. Lihat semua destinasi
6. Pilih paket (bisa lebih dari 1), menampilkan total harga
7. Lihat semua paket beserta destinasinya
8. Hapus paket wisata (beserta relasinya)
9. Hapus destinasi (beserta relasinya)
10. Cari paket (kata kunci nama)
11. Cari destinasi (kata kunci nama/lokasi) dan paket yang mengunjunginya
12. Lihat paket urut harga termurah (BST, inorder)
13. Cari paket sesuai budget (BST)

## Cara Menjalankan

Buka ketiga file dalam satu project Code::Blocks lalu Build and Run, atau lewat terminal:

```
g++ main.cpp mll.cpp -o travel
./travel
```
