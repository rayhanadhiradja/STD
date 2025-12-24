#ifndef HEADER_H_INCLUDED
#define HEADER_H_INCLUDED

#include <iostream>
#include <string>

// --- MACROS ---
#define first(LP) (LP).first
#define first(LC) (LC).first
#define last(LC) (LC).last
#define first(LR) (LR).first

#define info(p) (p)->info
#define next(p) (p)->next
#define prev(p) (p)->prev

#define pChild(p) (p)->pChild
#define pParent(p) (p)->pParent

using namespace std;

// --- STRUKTUR DATA INFO (Payload) ---

struct buku { // Disesuaikan dari 'barang'
    string judulBuku; // Menggantikan namaBarang, lebih cocok untuk searching
    string genre;     // Menggantikan jenisBarang
    int tahunTerbit;  // Menggantikan hargaBarang (diubah ke int agar logis)
    int idBuku;       // Menggantikan idBarang, Primary Key
};

struct penulis { // Disesuaikan dari 'pengguna'
    string nama;      // Primary Key
    string kewarganegaraan; // Disesuaikan dari usia
    string kotaLahir; // Disesuaikan dari asal
    // Tambahkan ID Penulis jika diperlukan, tapi 'nama' bisa jadi Key
};

typedef struct buku infoParent;
typedef struct penulis infoChild;

// --- TIPE ADRESS (Pointer) ---

typedef struct elmBuku *adrParent; // Disesuaikan dari elmbarang
typedef struct elmPenulis *adrChild; // Disesuaikan dari elmpengguna
typedef struct elmConnection *adrConnect; // Tetap sama

// --- STRUKTUR ELEMENT (NODE) ---

struct elmBuku { // Parent List: Single Linked List
    infoParent info;
    adrParent next;
};

struct elmPenulis { // Child List: Double Linked List (sesuai header teman Anda)
    infoChild info;
    adrChild next;
    adrChild prev;
};

struct elmConnection { // Connection List
    adrParent pParent; // Pointer ke Buku yang berelasi
    adrChild pChild;   // Pointer ke Penulis yang berelasi
    adrConnect next;   // Pointer ke relasi berikutnya
};

// --- STRUKTUR LIST (HEAD) ---

struct listParent {
    adrParent first;
};

struct listChild {
    adrChild first;
    adrChild last;
};

struct listConnect {
    adrConnect first;
};

// --- FUNCTION PROTOTYPES (Disesuaikan) ---
// Note: Perubahan utama ada di nama variabel (Buku/Penulis) dan parameter searching.

// Creating The List;
void createListParent(listParent &LP);
void createListChild(listChild &LC);
void createListConnection(listConnect &LR);

// Allocating for the Element for Each List;
adrParent allocateP(infoParent x);
adrChild allocateC(infoChild x);
adrConnect allocateR();

// Insertion For Parent (Buku);
void insertFirstParent(listParent &LP, adrParent p);
void insertAfterParent(listParent &LP, adrParent prec,adrParent p);
void insertLastParent(listParent &LP, adrParent p);

// Insertion for Child (Penulis);
void insertFirstChild(listChild &LC, adrChild p);
void insertAfterChild(listChild &LC, adrChild prec,adrChild p);
void insertLastChild(listChild &LC, adrChild p);

// Insertion for Connection (Relation);
void insertFirstConnection(listConnect &LR, adrConnect p);
void insertAfterConnection(listConnect &LR, adrConnect prec, adrConnect p);
void insertLastConnection(listConnect &LR, adrConnect p);

// Deletion for Parent (Buku); (DeleteParent harus hapus relasi terkait di LR)
void deleteFirstParent(listConnect &LR,listParent &LP, adrParent &p); // Tambah & pada p untuk return value
void deleteAfterParent(listConnect &LR,listParent &LP, adrParent prec, adrParent &p);
void deleteLastParent(listConnect &LR,listParent &LP, adrParent &p);
void DeleteThatParent(listConnect &LR,listParent &LP, int idBuku); // Delete by Key (ID Buku)

// Deletion for Child (Penulis); (DeleteChild harus hapus relasi terkait di LR)
void deleteFirstChild(listConnect &LR, listChild &LC, adrChild &p);
void deleteAfterChild(listConnect &LR,listChild &LC, adrChild prec, adrChild &p);
void deleteLastChild(listConnect &LR,listChild &LC, adrChild &p);
void deleteThatChild(listConnect &LR,listChild &LC, string namaPenulis); // Delete by Key (Nama Penulis)

// Deletion for Connection;
void deleteFirstConnection(listConnect &LR, adrConnect &p);
void deleteAfterConnection(listConnect &LR, adrConnect prec, adrConnect &p);
void deleteLastConnection(listConnect &LR, adrConnect &p);
void deleteThatConnection(listConnect &LR, adrConnect prec);

// Searching;
adrParent searchParent(listParent LP, int idBuku); // Search by ID Buku
adrChild searchChild(listChild LC, string namaPenulis); // Search by Nama Penulis
adrConnect searchRelation(listConnect LR, int idBuku, string namaPenulis); // Find relasi spesifik

// Show List;
void showAllParent(listParent LP);
void showAllChild(listChild LC);
void showChildFromParent(listParent LP,listConnect LR, int idBuku); // Show Penulis dari Buku tertentu
void showParentFromChild(listChild LC, listConnect LR, string namaPenulis); // Show Buku dari Penulis tertentu
void showInfoRelation(listParent LP, listChild LC, listConnect LR);

// Connecting;
void connect(listConnect &LR, adrParent parent, adrChild child); // Hilangkan parameter adrConnect p, pakai allocateR() di dalam

// Count all the element that are in the relation;
int countJumlahChildFromSpecificParent(listConnect LR, int idBuku); // Count Penulis dari Buku tertentu
int countJumlahParentFromSpecificChild(listConnect LR, string namaPenulis); // Count Buku dari Penulis tertentu
int countJumlahChildNoParent(listChild LC, listConnect LR); // Count Penulis yang tidak menulis Buku apapun
int countJumlahParentNoChild(listParent LP, listConnect LR); // Count Buku yang tidak memiliki Penulis

// Change Specific Relation
// Mengganti Penulis dari Buku tertentu (edit relasi)
void changeChildFromSpecificParent(listChild &LC,listConnect &LR, int CariIdBuku, string cariNamaPenulisLama, string namaPenulisBaru);
// Mengganti Buku dari Penulis tertentu (edit relasi)
void changeParentFromSpecificChild(listParent &LP,listConnect &LR, int CariIdBukuLama, string cariNamaPenulis, int IdBukuBaru);

// Menu
void menu(int &pilih);
void menuInsert(int &pilih);
void menuDelete(int &pilih);

#endif // HEADER_H_INCLUDED
