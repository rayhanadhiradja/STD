#include "MLL.h"
#include <iostream>
using namespace std;

int main(){
    listParent LP;
    listChild LC;
    listConnect LR;

    adrParent p;
    adrParent precParent;

    adrChild q;
    adrChild precChild;

    adrConnect t;
    adrConnect r;

    infoParent u;

    infoChild b;

    int pilih;
    int subpilih;

    int idBuku;
    int IdBukuBaru;

    string namaPenulis;
    string namaPenulisBaru;

    bool isExit = false ;

    createListParent(LP);
    createListChild(LC);
    createListConnection(LR);

    cout << "||========================================================||" << endl;
    cout << "||                                                        ||" << endl;
    cout << "||          SISTEM MANAJEMEN BUKU DAN PENULIS             ||" << endl;
    cout << "||              (Multi Linked List M:N)                   ||" << endl;
    cout << "||                                                        ||" << endl;
    cout << "||          M Ataulloh Al Ghafiqi Alvin - 103032430004    ||" << endl;
    cout << "||          Stephen Adiradja - 103032400136               ||" << endl;
    cout << "||          Andrian Karim - 103032400046                  ||" << endl;
    cout << "||                                                        ||" << endl;
    cout << "||========================================================||" << endl;


    while(isExit != true){
        menu(pilih);
        cin >> pilih;

        if (pilih == 1){
            cout << "Masukkan pilihan" << endl;
            menuInsert(pilih);
            cin >> pilih;

            if (pilih == 1 || pilih == 2 || pilih == 3) {
                cout << "Masukkan ID Buku: ";
                cin >> u.idBuku ;
                cout << "Masukkan Judul Buku: ";
                cin.ignore();
                getline(cin, u.judulBuku);
                cout << "Masukkan Genre Buku: ";
                getline(cin, u.genre);
                cout << "Masukkan Tahun Terbit: ";
                cin >> u.tahunTerbit;

                p = allocateP(u);
            }

            if (pilih == 1) {
                insertFirstParent(LP, p);
            } else if (pilih == 2) {
                insertLastParent(LP, p);
            } else if (pilih == 3) {
                showAllParent(LP);
                cout << "Masukkan ID Buku yang ingin di cari untuk memasukkan data setelahnya: ";
                cin >> idBuku;
                precParent = searchParent(LP,idBuku);
                insertAfterParent(LP, precParent, p);
            } else {
                pilih = 999;
            }

        } else if (pilih == 2){
            cout << "Masukkan pilihan" << endl;
            menuInsert(pilih);
            cin >> pilih;

            if (pilih == 1 || pilih == 2 || pilih == 3) {
                cout << "Masukkan Nama Penulis: ";
                cin.ignore();
                getline(cin, b.nama);
                cout << "Masukkan Kewarganegaraan Penulis: ";
                getline(cin, b.kewarganegaraan);
                cout << "Masukkan Kota Lahir Penulis: ";
                getline(cin, b.kotaLahir);

                q = allocateC(b);
            }

            if (pilih == 1) {
                insertFirstChild(LC, q);
            } else if (pilih == 2) {
                insertLastChild(LC, q);
            } else if (pilih == 3) {
                showAllChild(LC);
                cout << "Masukkan Nama Penulis yang ingin di cari untuk memasukkan data setelahnya: ";
                cin >> namaPenulis;
                precChild = searchChild(LC,namaPenulis);
                insertAfterChild(LC, precChild,q);
            } else {
                pilih = 999;
            }

        } else if (pilih == 3) {
            cout << endl;
            cout << endl;
            showAllParent(LP);
            t = allocateR();
            cout << "Masukkan ID Buku yang ingin disambungkan: ";
            cin >> idBuku;
            showAllChild(LC);
            cout << "Masukkan Nama Penulis yang ingin disambungkan: ";
            cin >> namaPenulis;

            precParent = searchParent(LP,idBuku);
            precChild = searchChild(LC,namaPenulis);

            if (precParent != NULL && precChild != NULL) {
                if (searchRelation(LR, idBuku, namaPenulis) == NULL) {
                    connect(LR,precParent,precChild);
                } else {
                    cout << "Relasi antara Buku ID " << idBuku << " dan Penulis " << namaPenulis << " sudah ada." << endl;
                }
            } else {
                cout << "Pastikan data ID Buku dan Nama Penulis yang dimasukkan benar" << endl;
            }

        } else if (pilih == 4){
            cout << endl;
            cout << endl;
            showAllParent(LP);
            cout << endl;
            menuDelete(subpilih);
            cin >> subpilih;

            if (subpilih == 1) {
                deleteFirstParent(LR,LP,p);
            } else if (subpilih == 2) {
                deleteLastParent(LR,LP,p);
            } else if (subpilih == 3) {
                showAllParent(LP);
                cout << "Masukkan ID Buku sebelum data yang dihapus: ";
                cin >> idBuku;
                precParent = searchParent(LP,idBuku);
                deleteAfterParent(LR,LP,precParent,p);
            } else if (subpilih == 4) {
                showAllParent(LP);
                cout << "Masukkan ID Buku yang dihapus: ";
                cin >> idBuku;
                DeleteThatParent(LR,LP,idBuku);
            } else {
                pilih = 999;
            }

        } else if (pilih == 5) {
            cout << endl;
            cout << endl;
            showAllChild(LC);
            cout << endl;
            menuDelete(subpilih);
            cin >> subpilih;

            if (subpilih == 1) {
                deleteFirstChild(LR,LC,q);
            } else if (subpilih == 2) {
                deleteLastChild(LR,LC,q);
            } else if (subpilih == 3) {
                showAllChild(LC);
                cout << "Masukkan Nama Penulis sebelum data yang dihapus: ";
                cin >> namaPenulis;
                precChild = searchChild(LC,namaPenulis);
                deleteAfterChild(LR,LC,precChild,q);
            } else if (subpilih == 4) {
                showAllChild(LC);
                cout << "Masukkan Nama Penulis yang dihapus: ";
                cin >> namaPenulis;
                deleteThatChild(LR,LC,namaPenulis);
            } else {
                pilih = 999;
            }

        } else if (pilih == 6){
            cout << endl;
            cout << endl;
            showInfoRelation(LP,LC,LR);
            cout << endl;
            menuDelete(subpilih);
            cin >> subpilih;

            if (subpilih == 1) {
                deleteFirstConnection(LR,t);
            } else if (subpilih == 2) {
                deleteLastConnection(LR,t);
            } else if (subpilih == 3) {
                showInfoRelation(LP,LC,LR);
                cout << "Masukkan ID Buku dan Nama Penulis yang sesuai, sebelum relasi yang dihapus: " << endl;
                cout << "ID Buku (Predecessor): ";
                cin >> idBuku;
                cout << "Nama Penulis (Predecessor): ";
                cin >> namaPenulis;

                r = searchRelation(LR,idBuku,namaPenulis);
                deleteAfterConnection(LR,r,t);
            } else if (subpilih == 4) {
                showInfoRelation(LP,LC,LR);
                cout << "Masukkan ID Buku dan Nama Penulis dari relasi yang akan dihapus: " << endl;
                cout << "ID Buku: ";
                cin >> idBuku;
                cout << "Nama Penulis: ";
                cin >> namaPenulis;

                r = searchRelation(LR,idBuku,namaPenulis);
                deleteThatConnection(LR,r);
            } else {
                pilih = 999;
            }

        } else if (pilih == 7) {
            cout << "Masukkan ID Buku yang ingin dicari untuk ditampilkan: ";
            cin >> idBuku;
            p = searchParent(LP,idBuku);
            if (p == NULL) {
                cout << "ID Buku tidak ditemukan" << endl;
            } else {
                cout << "ID Buku ditemukan" << endl;
                cout << endl;
                cout << "ID Buku: " << info(p).idBuku << endl;
                cout << "Judul Buku: " << info(p).judulBuku << endl;
                cout << "Genre: " << info(p).genre << endl;
                cout << "Tahun Terbit: " << info(p).tahunTerbit << endl;
            }

        } else if (pilih == 8) {
            cout << "Masukkan Nama Penulis yang ingin dicari untuk ditampilkan: ";
            cin >> namaPenulis;
            q = searchChild(LC,namaPenulis);
            if (q == NULL) {
                cout << "Nama Penulis tidak ditemukan" << endl;
            } else {
                cout << "Nama Penulis ditemukan" << endl;
                cout << endl;
                cout << "Nama Penulis: " << info(q).nama << endl;
                cout << "Kewarganegaraan: " << info(q).kewarganegaraan << endl;
                cout << "Kota Lahir: " << info(q).kotaLahir << endl;
            }

        } else if (pilih == 9) {
            cout << "Masukkan ID Buku yang ingin dicari: ";
            cin >> idBuku;
            cout << "Masukkan Nama Penulis yang ingin dicari: ";
            cin >> namaPenulis;
            t = searchRelation(LR,idBuku,namaPenulis);
            if (t == NULL) {
                cout << "Relasi Buku ID " << idBuku << " dan Penulis " << namaPenulis << " tidak ditemukan" << endl;
            } else {
                cout << "Relasi Ditemukan" << endl;
                cout << "Buku (Parent):" << endl;
                cout << "   ID: " << info(pParent(t)).idBuku << " ====> Judul: " << info(pParent(t)).judulBuku << endl;
                cout << "   Genre: " << info(pParent(t)).genre << " ====> Tahun Terbit: " << info(pParent(t)).tahunTerbit << endl;
                cout << "Penulis (Child):" << endl;
                cout << "   Nama: " << info(pChild(t)).nama << " ====> Kewarganegaraan: " << info(pChild(t)).kewarganegaraan << endl;
                cout << "   Asal: " << info(pChild(t)).kotaLahir << endl;
                cout << "------------------------------------" << endl;
            }

        } else if (pilih == 10){
            cout << endl;
            cout << "=======================DAFTAR BUKU========================" << endl;
            cout << endl;
            showAllParent(LP);

        } else if (pilih == 11){
            cout << "======================DAFTAR PENULIS=======================" << endl;
            cout << endl;
            showAllChild(LC);

        } else if (pilih == 12) {
            cout << "Masukkan ID Buku: ";
            cin >> idBuku;
            countJumlahChildFromSpecificParent(LR,idBuku);

        } else if (pilih == 13) {
            cout << "Masukkan Nama Penulis: ";
            cin >> namaPenulis;
            countJumlahParentFromSpecificChild(LR,namaPenulis);

        } else if (pilih == 14) {
            cout << "Tampilkan data Buku dan Penulis yang berelasi berdasarkan Penulis:" << endl;
            showAllChild(LC);
            cout << "Masukkan Nama Penulis yang ingin dicari bukunya: ";
            cin >> namaPenulis;
            showParentFromChild(LC,LR, namaPenulis);

        } else if (pilih == 15) {
            cout << "Tampilkan data Penulis dan Buku yang berelasi berdasarkan Buku:" << endl;
            showAllParent(LP);
            cout << "Masukkan ID Buku yang ingin dicari penulisnya: ";
            cin >> idBuku;
            showChildFromParent(LP,LR, idBuku);

        } else if (pilih == 16) {
            countJumlahChildNoParent(LC,LR);

        } else if (pilih == 17) {
            countJumlahParentNoChild(LP,LR);

        } else if (pilih == 18) {
            cout << "Masukkan ID Buku yang ingin diubah relasinya: ";
            cin >> idBuku;
            cout << "Masukkan Nama Penulis LAMA yang ingin diganti: ";
            cin >> namaPenulis;
            cout << "Masukkan Nama Penulis BARU sebagai pengganti: ";
            cin >> namaPenulisBaru;
            changeChildFromSpecificParent(LC,LR,idBuku,namaPenulis,namaPenulisBaru);

        } else if (pilih == 19) {
            cout << "Masukkan ID Buku LAMA yang ingin diubah relasinya: ";
            cin >> idBuku;
            cout << "Masukkan Nama Penulis yang ingin diubah relasi bukunya: ";
            cin >> namaPenulis;
            cout << "Masukkan ID Buku BARU sebagai pengganti: ";
            cin >> IdBukuBaru;
            changeParentFromSpecificChild(LP,LR,idBuku,namaPenulis,IdBukuBaru);

        } else if (pilih == 20) {
            showInfoRelation(LP,LC,LR);

        } else if (pilih == 21) {
            isExit = true;
        }
    }
}
