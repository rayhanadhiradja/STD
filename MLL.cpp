#include "MLL.h"
#include <iostream>
#include <string>

using namespace std;

void createListParent(listParent &LP) {
    first(LP) = nullptr;
}

void createListChild(listChild &LC) {
    first(LC) = nullptr;
    last(LC) = nullptr;
}

void createListConnection(listConnect &LR) {
    first(LR) = nullptr;
}

adrParent allocateP(infoParent x) {
    adrParent p = new elmBuku;
    info(p) = x;
    next(p) = nullptr;
    return p;
}

adrChild allocateC(infoChild x) {
    adrChild p = new elmPenulis;
    info(p) = x;
    next(p) = nullptr;
    prev(p) = nullptr;
    return p;
}

adrConnect allocateR() {
    adrConnect p = new elmConnection;
    pParent(p) = nullptr;
    pChild(p) = nullptr;
    next(p) =   nullptr;
    return p;
}

void insertFirstParent(listParent &LP, adrParent p) {
  if (first(LP) == nullptr) {
    first(LP) = p;
  } else {
    next(p) = first(LP);
    first(LP) = p;
  }
  cout << "========================DATA BUKU DITAMBAHKAN====================" << endl;
}

void insertAfterParent(listParent &LP, adrParent prec, adrParent p) {
    if (prec == nullptr) {
        cout << "Predecessor tidak ditemukan" << endl;
    } else {
        if (next(prec) == nullptr) {
            next(prec) = p;
        } else {
            next(p) = next(prec);
            next(prec) = p;
        }
        cout << "========================DATA BUKU DITAMBAHKAN====================" << endl;
    }
}

void insertLastParent(listParent &LP, adrParent p) {
    adrParent q;
    if (first(LP) == nullptr) {
        first(LP) = p;
    } else {
        q = first(LP);
        while (next(q) != nullptr ) {
            q = next(q);
        }
        next(q) = p;
    }
    cout << "========================DATA BUKU DITAMBAHKAN====================" << endl;
}

void insertFirstChild(listChild &LC, adrChild p) {
    if (first(LC) == nullptr) {
        first(LC) = p;
        last(LC) = p;
    } else {
        next(p) = first(LC);
        prev(first(LC)) = p;
        first(LC) = p;
    }
    cout << "========================DATA PENULIS DITAMBAHKAN====================" << endl;
}

void insertAfterChild(listChild &LC, adrChild prec, adrChild p) {
    if (prec == nullptr) {
        cout << "Predecessor tidak ditemukan" << endl;
    } else {
        if (first(LC) == nullptr) {
            first(LC) = p;
            last(LC) = p;
        } else if (prec == last(LC)){
            prev(p) = last(LC);
            next(last(LC)) = p;
            last(LC) = p;
        } else {
            next(p) = next(prec);
            prev(next(prec)) = p;
            prev(p) = prec;
            next(prec) = p;
        }
        cout << "========================DATA PENULIS DITAMBAHKAN====================" << endl;
    }
}

void insertLastChild(listChild &LC, adrChild p) {
    if (last(LC) == nullptr) {
        first(LC) = p;
        last(LC) = p;
    } else {
        prev(p) = last(LC);
        next(last(LC)) = p;
        last(LC) = p;
    }
    cout << "========================DATA PENULIS DITAMBAHKAN====================" << endl;
}

void insertFirstConnection(listConnect &LR, adrConnect p) {
  if (first(LR) == nullptr) {
    first(LR) = p;
  } else {
    next(p) = first(LR);
    first(LR) = p;
  }
  cout << "========================RELASI DITAMBAHKAN====================" << endl;
}

void insertAfterConnection(listConnect &LR, adrConnect prec, adrConnect p) {
    if (prec == nullptr) {
        cout << "Predecessor tidak ditemukan" << endl;
    } else {
        if (next(prec) == nullptr) {
            next(prec) = p;
        } else {
            next(p) = next(prec);
            next(prec) = p;
        }
        cout << "========================RELASI DITAMBAHKAN====================" << endl;
    }
}

void insertLastConnection(listConnect &LR, adrConnect p) {
    adrConnect q;
    if (first(LR) == nullptr) {
        first(LR) = p;
    } else {
        q = first(LR);
        while (next(q) != nullptr ) {
            q = next(q);
        }
        next(q) = p;
    }
    cout << "========================RELASI DITAMBAHKAN====================" << endl;
}

void deleteThatConnectionByAddress(listConnect &LR, adrConnect prec) {
    adrConnect q;
    if (prec == nullptr) {
        return;
    }

    if (first(LR) == prec) {
        adrConnect p = first(LR);
        first(LR) = next(first(LR));
        next(p) = nullptr;
        delete p;
    } else {
        q = first(LR);
        while (next(q) != nullptr && next(q) != prec) {
            q = next(q);
        }
        if (next(q) == prec) {
             adrConnect p = next(q);
             next(q) = next(p);
             next(p) = nullptr;
             delete p;
        }
    }
}

void deleteFirstParent(listConnect &LR,listParent &LP, adrParent &p) {
    if (first(LP) == nullptr) {
        cout << "List Buku kosong" << endl;
        p = nullptr;
        return;
    }

    p = first(LP);
    adrConnect q = first(LR);

    while (q != nullptr) {
        adrConnect next_q = next(q);
        if (pParent(q) == p) {
            deleteThatConnectionByAddress(LR, q);
        }
        q = next_q;
    }

    if (next(first(LP)) == nullptr) {
        first(LP) = nullptr;
    } else {
        first(LP) = next(first(LP));
        next(p) = nullptr;
    }
    cout << "========================DATA BUKU DIHAPUS====================" << endl;
    delete p;
}

void deleteLastParent(listConnect &LR,listParent &LP, adrParent &p) {
    adrParent q;
    if (first(LP) == nullptr) {
        cout << "List Buku kosong" << endl;
        p = nullptr;
        return;
    } else if (next(first(LP)) == nullptr) {
        deleteFirstParent(LR, LP, p);
        return;
    }

    q = first(LP);
    while (next(next(q)) != nullptr) {
        q = next(q);
    }
    p = next(q);

    adrConnect t = first(LR);
    while (t != nullptr) {
        adrConnect next_t = next(t);
        if (pParent(t) == p) {
            deleteThatConnectionByAddress(LR, t);
        }
        t = next_t;
    }
    next(q) = nullptr;
    cout << "========================DATA BUKU DIHAPUS====================" << endl;
    delete p;
}

void deleteAfterParent(listConnect &LR,listParent &LP, adrParent prec, adrParent &p) {
    if (prec == nullptr || next(prec) == nullptr) {
        cout << "Predecessor tidak valid atau tidak ada elemen setelahnya" << endl;
        p = nullptr;
        return;
    }

    p = next(prec);
    adrConnect q = first(LR);

    while (q != nullptr) {
        adrConnect next_q = next(q);
        if (pParent(q) == p) {
            deleteThatConnectionByAddress(LR, q);
        }
        q = next_q;
    }

    next(prec) = next(p);
    next(p) = nullptr;

    cout << "========================DATA BUKU DIHAPUS====================" << endl;
    delete p;
}

void DeleteThatParent(listConnect &LR,listParent &LP, int idBuku) {
    adrParent p = searchParent(LP, idBuku);
    if (p == nullptr) {
        cout << "Buku dengan ID " << idBuku << " tidak ditemukan." << endl;
        return;
    }

    if (p == first(LP)) {
        deleteFirstParent(LR, LP, p);
    } else {
        adrParent prec = first(LP);
        while (next(prec) != nullptr && next(prec) != p) {
            prec = next(prec);
        }
        if (next(p) == nullptr) {
            deleteLastParent(LR, LP, p);
        } else {
            deleteAfterParent(LR, LP, prec, p);
        }
    }
}


void deleteFirstChild(listConnect &LR,listChild &LC, adrChild &p) {
    if (first(LC) == nullptr) {
        cout << "List Penulis kosong" << endl;
        p = nullptr;
        return;
    }

    p = first(LC);
    adrConnect q = first(LR);

    while (q != nullptr) {
        adrConnect next_q = next(q);
        if (pChild(q) == p) {
            deleteThatConnectionByAddress(LR, q);
        }
        q = next_q;
    }

    if (first(LC) == last(LC)) {
        first(LC) = nullptr;
        last(LC) = nullptr;
    } else {
        first(LC) = next(first(LC));
        prev(first(LC)) = nullptr;
        next(p) = nullptr;
    }
    cout << "========================DATA PENULIS DIHAPUS====================" << endl;
    delete p;
}

void deleteLastChild(listConnect &LR,listChild &LC, adrChild &p) {
    if (first(LC) == nullptr) {
        cout << "List Penulis kosong" << endl;
        p = nullptr;
        return;
    } else if (first(LC) == last(LC)) {
        deleteFirstChild(LR, LC, p);
        return;
    }

    p = last(LC);
    adrConnect t = first(LR);

    while (t != nullptr) {
        adrConnect next_t = next(t);
        if (pChild(t) == p) {
            deleteThatConnectionByAddress(LR, t);
        }
        t = next_t;
    }

    last(LC) = prev(last(LC));
    next(last(LC)) = nullptr;
    prev(p) = nullptr;
    cout << "========================DATA PENULIS DIHAPUS====================" << endl;
    delete p;
}

void deleteAfterChild(listConnect &LR,listChild &LC, adrChild prec, adrChild &p) {
    if (prec == nullptr || next(prec) == nullptr) {
        cout << "Predecessor tidak valid atau tidak ada elemen setelahnya" << endl;
        p = nullptr;
        return;
    }

    p = next(prec);
    adrConnect q = first(LR);

    while (q != nullptr) {
        adrConnect next_q = next(q);
        if (pChild(q) == p) {
            deleteThatConnectionByAddress(LR, q);
        }
        q = next_q;
    }

    if (next(prec) == last(LC)) {
        deleteLastChild(LR, LC, p);
    } else {
        next(prec) = next(p);
        prev(next(p)) = prec;
        next(p) = nullptr;
        prev(p) = nullptr;
        cout << "========================DATA PENULIS DIHAPUS====================" << endl;
        delete p;
    }
}

void deleteThatChild(listConnect &LR,listChild &LC, string namaPenulis) {
    adrChild p = searchChild(LC, namaPenulis);
    if (p == nullptr) {
        cout << "Penulis dengan nama " << namaPenulis << " tidak ditemukan." << endl;
        return;
    }

    if (p == first(LC)) {
        deleteFirstChild(LR, LC, p);
    } else if (p == last(LC)) {
        deleteLastChild(LR, LC, p);
    } else {
        adrChild prec = prev(p);
        deleteAfterChild(LR, LC, prec, p);
    }
}

void deleteFirstConnection(listConnect &LR, adrConnect &p) {
    if (first(LR) == nullptr) {
        cout << "List relasi kosong" << endl;
        p = nullptr;
    } else {
        p = first(LR);
        first(LR) = next(first(LR));
        next(p) = nullptr;
        cout << "========================RELASI DIHAPUS====================" << endl;
        delete p;
    }
}

void deleteAfterConnection(listConnect &LR, adrConnect prec, adrConnect &p) {
    if (first(LR) == nullptr || prec == nullptr || next(prec) == nullptr) {
        cout << "Tidak ada elemen yang bisa dihapus setelah predecessor" << endl;
        p = nullptr;
    } else {
        p = next(prec);
        next(prec) = next(p);
        next(p) = nullptr;
        cout << "========================RELASI DIHAPUS====================" << endl;
        delete p;
    }
}

void deleteLastConnection(listConnect &LR, adrConnect &p) {
    adrConnect q;
    if (first(LR) == nullptr) {
        cout << "List relasi kosong"<< endl;
        p = nullptr;
    } else if (next(first(LR)) == nullptr) {
        p = first(LR);
        first(LR) = nullptr;
        cout << "========================RELASI DIHAPUS====================" << endl;
        delete p;
    } else {
        q = first(LR);
        while (next(next(q)) != nullptr) {
            q = next(q);
        }
        p = next(q);
        next(q) = nullptr;
        cout << "========================RELASI DIHAPUS====================" << endl;
        delete p;
    }
}

void deleteThatConnection(listConnect &LR, adrConnect prec) {
    deleteThatConnectionByAddress(LR, prec);
    cout << "========================RELASI DIHAPUS====================" << endl;
}


adrParent searchParent(listParent LP, int idBuku){
    adrParent p;
    p = first(LP);
    cout << "Mencari ID Buku..." << endl;
    while ( p != nullptr) {
        if (info(p).idBuku == idBuku) {
            cout << "ID Buku telah ditemukan" << endl;
            return p;
        } else {
            p = next(p);
        }
    }
    cout << "ID Buku tidak ditemukan" << endl;
    return nullptr;
}

adrChild searchChild(listChild LC, string namaPenulis){
    adrChild p;
    p = first(LC);
    cout << "Mencari Nama Penulis..." << endl;
    while ( p != nullptr) {
        if (info(p).nama == namaPenulis) {
            cout << "Nama Penulis telah ditemukan" << endl;
            return p;
        } else {
            p = next(p);
        }
    }
    cout << "Nama Penulis tidak ditemukan" << endl;
    return nullptr;
}

adrConnect searchRelation(listConnect LR, int idBuku, string namaPenulis){
    adrConnect p;
    p = first(LR);
    cout << "Mencari Relasi yang Terhubung..." << endl;
    while (p != nullptr) {
        if (pParent(p) != nullptr && pChild(p) != nullptr) {
            if (info(pParent(p)).idBuku == idBuku && info(pChild(p)).nama == namaPenulis) {
                cout << "Relasi telah ditemukan" << endl;
                return p;
            }
        }
        p = next(p);
    }
    cout << "Relasi tidak ditemukan" << endl;
    return nullptr;
}

void showAllParent(listParent LP){
    adrParent p;
    int i = 0;
    p = first(LP);
    cout << "====================INFORMASI BUKU============================" << endl;
    if (p == nullptr) {
        cout << "List Buku Kosong." << endl;
    }
    while (p != nullptr) {
        cout << "   Urutan ke-" << i+1 << endl;
        cout << "   ID Buku: ";
        cout << info(p).idBuku << endl;
        cout << "   Judul Buku: ";
        cout << info(p).judulBuku << endl;
        cout << "   Genre: ";
        cout << info(p).genre << endl;
        cout << "   Tahun Terbit: ";
        cout << info(p).tahunTerbit << endl;
        cout << "============================================================" << endl;
        i++;
        p = next(p);
    }
}

void showAllChild(listChild LC){
    adrChild p;
    int i = 0;
    p = first(LC);
    cout << "====================INFORMASI PENULIS=========================" << endl;
    if (p == nullptr) {
        cout << "List Penulis Kosong." << endl;
    }
    while (p != nullptr) {
        cout << "   Urutan ke-" << i+1 << endl;
        cout << "   Nama Penulis: ";
        cout << info(p).nama << endl;
        cout << "   Kewarganegaraan: ";
        cout << info(p).kewarganegaraan << endl;
        cout << "   Kota Lahir: ";
        cout << info(p).kotaLahir << endl;
        cout << "============================================================" << endl;
        i++;
        p = next(p);
    }
}

void showParentFromChild(listChild LC, listConnect LR, string namaPenulisCari){
    adrChild child = searchChild(LC, namaPenulisCari);
    if (child == nullptr) {
        cout << "Penulis tidak ditemukan." << endl;
        return;
    }

    cout << " Nama Penulis: " << info(child).nama << endl;
    cout << " Data Buku yang ditulis:" << endl;
    bool found = false;
    adrConnect relation = first(LR);
    while (relation != nullptr) {
        if (pChild(relation) == child && pParent(relation) != nullptr) {
            adrParent parent = pParent(relation);
            cout << "   > ID Buku: " << info(parent).idBuku << endl;
            cout << "     Judul Buku: " << info(parent).judulBuku << endl;
            cout << "     Genre: " << info(parent).genre << endl;
            cout << "     Tahun Terbit: " << info(parent).tahunTerbit << endl;
            found = true;
        }
        relation = next(relation);
    }
    if (!found) {
        cout << "Tidak ada data Buku yang terhubung dengan Penulis ini." << endl;
    }
    cout << endl;
}


void showChildFromParent(listParent LP, listConnect LR, int idBukuCari) {
    adrParent parent = searchParent(LP, idBukuCari);
    if (parent == nullptr) {
        cout << "Buku tidak ditemukan." << endl;
        return;
    }

    cout << " ID Buku: " << info(parent).idBuku << " (" << info(parent).judulBuku << ")" << endl;
    cout << " Data Penulis yang berelasi:" << endl;

    bool found = false;
    adrConnect relation = first(LR);
    while (relation != nullptr) {
        if (pParent(relation) == parent && pChild(relation) != nullptr) {
            adrChild child = pChild(relation);
            cout << "   > Nama Penulis: " << info(child).nama << endl;
            cout << "     Kewarganegaraan: " << info(child).kewarganegaraan << endl;
            cout << "     Kota Lahir: " << info(child).kotaLahir << endl;
            found = true;
        }
        relation = next(relation);
    }
    if (!found) {
        cout << " Tidak ada Penulis yang terhubung dengan Buku ini." << endl;
    }
    cout << endl;
}


void connect(listConnect &LR, adrParent parent, adrChild child) {
    if (parent == nullptr || child == nullptr) {
        cout << "ERROR: Salah satu alamat (Buku/Penulis) tidak valid untuk dihubungkan." << endl;
        return;
    }
    adrConnect p = allocateR();
    pParent(p) = parent;
    pChild(p) = child;
    if (first(LR) == nullptr) {
        insertFirstConnection(LR,p);
    } else {
        insertLastConnection(LR,p);
    }
}

void showInfoRelation(listParent LP, listChild LC, listConnect LR){
    adrConnect p;
    p = first(LR);
    int i = 0;
    if (p == nullptr) {
        cout << "List Relasi kosong" << endl;
    } else {
        cout << "====================DATA RELASI BUKU - PENULIS======================" << endl;
        cout << endl;
        while (p != nullptr) {
            cout << "Relasi ke-" << i+1 << endl;
            if (pParent(p) != nullptr) {
                cout << "   [BUKU] ID Buku: " << info(pParent(p)).idBuku << endl;
                cout << "   [BUKU] Judul: " << info(pParent(p)).judulBuku << endl;
                cout << "   [BUKU] Genre: " << info(pParent(p)).genre << endl;
                cout << "   [BUKU] Tahun: " << info(pParent(p)).tahunTerbit << endl;
            } else {
                 cout << "   [BUKU] ERROR: Pointer Buku hilang/NULL" << endl;
            }
            cout << "------------------------------------------------------------" << endl;
            if (pChild(p) != nullptr) {
                cout << "   [PENULIS] Nama: " << info(pChild(p)).nama << endl;
                cout << "   [PENULIS] Kewarganegaraan: " << info(pChild(p)).kewarganegaraan << endl;
                cout << "   [PENULIS] Kota Lahir: " << info(pChild(p)).kotaLahir << endl;
            } else {
                 cout << "   [PENULIS] ERROR: Pointer Penulis hilang/NULL" << endl;
            }
            cout << "============================================================" << endl;
            cout << endl;
            i++;
            p = next(p);
        }
    }
}

int countJumlahChildFromSpecificParent(listConnect LR, int idBuku){
    adrConnect p;
    int count = 0;
    int i = 0;
    p = first(LR);
    cout << "Penulis yang menulis Buku ID " << idBuku << " :" << endl;
    while (p != nullptr) {
        if (pParent(p) != nullptr && info(pParent(p)).idBuku == idBuku) {
            cout << "   > Data ke-" << i+1 << endl;
            if (pChild(p) != nullptr) {
                cout << "     Nama: " << info(pChild(p)).nama << endl;
                cout << "     Kewarganegaraan: " << info(pChild(p)).kewarganegaraan << endl;
                cout << "     Kota Lahir: " << info(pChild(p)).kotaLahir << endl;
            }
            count++;
            i++;
        }
        p = next(p);
    }
    cout << endl;
    cout << "Total Penulis untuk Buku ID " << idBuku << " : " << count << endl;
    return count;
}

int countJumlahParentFromSpecificChild(listConnect LR, string namaPenulis){
    adrConnect p;
    int count = 0;
    int i = 0;
    p = first(LR);
    cout << "Buku yang ditulis oleh " << namaPenulis << " :" << endl;
    while (p != nullptr) {
        if (pChild(p) != nullptr && info(pChild(p)).nama == namaPenulis) {
            cout << "   > Data ke-" << i+1 << endl;
            if (pParent(p) != nullptr) {
                cout << "     ID Buku: " << info(pParent(p)).idBuku << endl;
                cout << "     Judul Buku: " << info(pParent(p)).judulBuku << endl;
                cout << "     Genre: " << info(pParent(p)).genre << endl;
                cout << "     Tahun Terbit: " << info(pParent(p)).tahunTerbit << endl;
            }
            i++;
            count++;
        }
        p = next(p);
    }
    cout << "Total Buku oleh " << namaPenulis << " : " << count << endl;
    return count;
}

int countJumlahChildNoParent(listChild LC, listConnect LR){
    adrChild p;
    adrConnect q;
    int countNoParent = 0;
    bool hasParent = false;
    p = first(LC);
    cout << "Penulis yang tidak menulis buku apapun:" << endl;
    while (p != nullptr) {
        q = first(LR);
        hasParent = false;
        while (q != nullptr) {
            if (pChild(q) == p){
                hasParent = true;
                break;
            }
            q = next(q);
        }
        if (!hasParent) {
            cout << " - " << info(p).nama << endl;
            countNoParent++;
        }
        p = next(p);
    }
    cout << "Jumlah Penulis yang tidak berelasi: " << countNoParent << endl;
    return countNoParent;
}

int countJumlahParentNoChild(listParent LP, listConnect LR){
    adrParent p;
    adrConnect q;
    int countNoChild = 0;
    bool hasChild = false;
    p = first(LP);
    cout << "Buku yang tidak memiliki Penulis yang terhubung:" << endl;
    while (p != nullptr) {
        q = first(LR);
        hasChild = false;
        while (q != nullptr) {
            if (pParent(q) == p){
                hasChild = true;
                break;
            }
            q = next(q);
        }
        if (!hasChild) {
            cout << " - " << info(p).judulBuku << " (ID: " << info(p).idBuku << ")" << endl;
            countNoChild++;
        }
        p = next(p);
    }
    cout << "Jumlah Buku yang tidak berelasi: " << countNoChild << endl;
    return countNoChild;
}

void changeChildFromSpecificParent(listChild &LC, listConnect &LR, int CariIdBuku, string cariNamaPenulisLama, string namaPenulisBaru){
    adrConnect p = first(LR);
    bool terubah = false;

    adrChild q_new = searchChild(LC, namaPenulisBaru);
    if (q_new == nullptr) {
        cout << "ERROR: Penulis baru (" << namaPenulisBaru << ") tidak ditemukan di List Penulis." << endl;
        return;
    }

    while (p != nullptr && !terubah) {
        if (pParent(p) != nullptr && pChild(p) != nullptr) {
             if (info(pParent(p)).idBuku == CariIdBuku && info(pChild(p)).nama == cariNamaPenulisLama) {
                pChild(p) = q_new;
                terubah = true;
                cout << "Relasi diubah: Buku ID " << CariIdBuku << " sekarang terhubung ke Penulis: " << namaPenulisBaru << endl;
            }
        }
        p = next(p);
    }

    if (!terubah) {
        cout << "Relasi lama (Buku ID " << CariIdBuku << " dengan Penulis " << cariNamaPenulisLama << ") tidak ditemukan" << endl;
    }
}

void changeParentFromSpecificChild(listParent &LP,listConnect &LR,int CariIdBukuLama, string cariNamaPenulis, int IdBukuBaru) {
    adrConnect p = first(LR);
    bool terubah = false;

    adrParent q_new = searchParent(LP, IdBukuBaru);
    if (q_new == nullptr) {
        cout << "ERROR: Buku baru (ID " << IdBukuBaru << ") tidak ditemukan di List Buku." << endl;
        return;
    }

    while (p != nullptr && !terubah) {
        if (pParent(p) != nullptr && pChild(p) != nullptr) {
            if (info(pParent(p)).idBuku == CariIdBukuLama && info(pChild(p)).nama == cariNamaPenulis) {
                pParent(p) = q_new;
                terubah = true;
                cout << "Relasi diubah: Penulis " << cariNamaPenulis << " sekarang terhubung ke Buku ID: " << IdBukuBaru << endl;
            }
        }
        p = next(p);
    }

    if (!terubah) {
        cout << "Relasi lama (Buku ID " << CariIdBukuLama << " dengan Penulis " << cariNamaPenulis << ") tidak ditemukan" << endl;
    }
}

void menu(int &pilih) {
    cout << "||========================================================||" << endl;
    cout << "||                                                        ||" << endl;
    cout << "||                       MENU UTAMA                       ||" << endl;
    cout << "||           (Sistem Manajemen Buku dan Penulis)          ||" << endl;
    cout << "||                                                        ||" << endl;
    cout << "|| 1.  Tambah Data Buku                                   ||" << endl;
    cout << "|| 2.  Tambah Data Penulis                                ||" << endl;
    cout << "|| 3.  Tambah Data untuk Menghubungkan (Relasi)           ||" << endl;
    cout << "|| 4.  Hapus Data Buku                                    ||" << endl;
    cout << "|| 5.  Hapus Data Penulis                                 ||" << endl;
    cout << "|| 6.  Hapus Data Relasi                                  ||" << endl;
    cout << "|| 7.  Mencari Data Buku                                  ||" << endl;
    cout << "|| 8.  Mencari Data Penulis                               ||" << endl;
    cout << "|| 9.  Mencari Data Relasi spesifik                       ||" << endl;
    cout << "|| 10. Tampilkan Daftar Data Buku                         ||" << endl;
    cout << "|| 11. Tampilkan Daftar Data Penulis                      ||" << endl;
    cout << "|| 12. Tampilkan Penulis dari Buku tertentu (dan Jumlah)  ||" << endl;
    cout << "|| 13. Tampilkan Buku dari Penulis tertentu (dan Jumlah)  ||" << endl;
    cout << "|| 14. Tunjukan setiap Penulis beserta Buku yang ditulis  ||" << endl;
    cout << "|| 15. Tunjukan setiap Buku beserta Penulisnya            ||" << endl;
    cout << "|| 16. Tampilkan jumlah Penulis yang Belum Menulis Buku   ||" << endl;
    cout << "|| 17. Tampilkan jumlah Buku yang Belum Punya Penulis     ||" << endl;
    cout << "|| 18. Ganti Penulis dari Buku Tertentu (Edit Relasi)     ||" << endl;
    cout << "|| 19. Ganti Buku dari Penulis Tertentu (Edit Relasi)     ||" << endl;
    cout << "|| 20. Tampilkan Semua Data Relasi                        ||" << endl;
    cout << "|| 21. Keluar Program                                     ||" << endl;
    cout << "||                                                        ||" << endl;
    cout << "||========================================================||" << endl;
    cout << "Masukkan angka sesuai pilihan di atas: ";
}

void menuInsert(int &pilih) {
    cout << "====================TAMBAH DATA (INSERT)====================" << endl;
    cout << " 1. Tambahkan data diawal" << endl;
    cout << " 2. Tambahkan data diakhir" << endl;
    cout << " 3. Tambahkan data setelah data tertentu" << endl;
    cout << " 4. Kembali ke menu utama" << endl;
    cout << "Masukkan angka sesuai pilihan di atas: ";
}

void menuDelete(int &pilih) {
    cout << "====================HAPUS DATA (DELETE)=====================" << endl;
    cout << " 1. Hapus data diawal" << endl;
    cout << " 2. Hapus data diakhir" << endl;
    cout << " 3. Hapus data setelah data tertentu" << endl;
    cout << " 4. Hapus data berdasarkan key (ID Buku / Nama Penulis)" << endl;
    cout << " 5. Kembali ke menu utama" << endl;
    cout << "Masukkan angka sesuai pilihan di atas: ";
}
