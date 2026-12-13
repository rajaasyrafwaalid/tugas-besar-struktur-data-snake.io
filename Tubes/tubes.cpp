#include "tubes.h"
#include <iostream>
#include <cstdlib>

using namespace std;

void buatUlar(Ular& ular, Titik kepalaAwal) {
    ular.head = nullptr;
    ular.tail = nullptr;
    ular.panjang = 0;
    for (int i = 2; i >= 0; i--) {
        Titik posisi;
        posisi.x = kepalaAwal.x - i;
        posisi.y = kepalaAwal.y;

        NodeUlar* nodeBaru = new NodeUlar;
        nodeBaru->posisi = posisi;
        nodeBaru->next = nullptr;
        if (ular.head == nullptr) {
            ular.head = nodeBaru;
            ular.tail = nodeBaru;
        } else {
            ular.tail->next = nodeBaru;
            ular.tail = nodeBaru;
        }
        ular.panjang++;
    }
}

void tambahKepala(Ular& ular, Titik posisiBaru) {
    NodeUlar* nodeBaru = new NodeUlar;
    nodeBaru->posisi = posisiBaru;
    nodeBaru->next = ular.head;
    ular.head = nodeBaru;
    if (ular.tail == nullptr) {
        ular.tail = nodeBaru;
    }
    ular.panjang++;
}

void hapusEkor(Ular& ular) {
    if (ular.head == nullptr) {
        return;
    }
    if (ular.head == ular.tail) {
        delete ular.head;
        ular.head = nullptr;
        ular.tail = nullptr;
        ular.panjang = 0;
        return;
    }
    NodeUlar* bantu = ular.head;
    while (bantu->next != ular.tail) {
        bantu = bantu->next;
    }
    delete ular.tail;
    ular.tail = bantu;
    ular.tail->next = nullptr;
    ular.panjang--;
}

bool posisiAdaDiUlar(Ular ular, Titik posisi) {
    NodeUlar* bantu = ular.head;
    while (bantu != nullptr) {
        if (bantu->posisi.x == posisi.x && bantu->posisi.y == posisi.y) {
            return true;
        }
        bantu = bantu->next;
    }
    return false;
}

void hapusSemuaUlar(Ular& ular) {
    NodeUlar* bantu = ular.head;
    while (bantu != nullptr) {
        NodeUlar* hapus = bantu;
        bantu = bantu->next;
        delete hapus;
    }
    ular.head = nullptr;
    ular.tail = nullptr;
    ular.panjang = 0;
}

bool posisiValid(Titik posisi) {
    return posisi.x >= 0 && posisi.x < LEBAR_ARENA &&
           posisi.y >= 0 && posisi.y < TINGGI_ARENA;
}

void buatMakanan(Ular ular, Titik& makanan) {
    if (ular.panjang >= LEBAR_ARENA * TINGGI_ARENA) {
        makanan.x = -1;
        makanan.y = -1;
        return;
    }
    do {
        makanan.x = rand() % LEBAR_ARENA;
        makanan.y = rand() % TINGGI_ARENA;
    } while (posisiAdaDiUlar(ular, makanan));
}

bool gerakkanUlar(Ular& ular, char arah, Titik& makanan, int& skor) {
    if (ular.head == nullptr) {
        return false;
    }
    Titik kepalaBaru = ular.head->posisi;
    switch (arah) {
        case 'W':
        case 'w':
            kepalaBaru.y--;
            break;
        case 'S':
        case 's':
            kepalaBaru.y++;
            break;
        case 'A':
        case 'a':
            kepalaBaru.x--;
            break;
        case 'D':
        case 'd':
            kepalaBaru.x++;
            break;
        default:
            return true;
    }
    if (!posisiValid(kepalaBaru)) {
        return false;
    }
    bool makan = (kepalaBaru.x == makanan.x && kepalaBaru.y == makanan.y);
    NodeUlar* bantu = ular.head;
    while (bantu != nullptr) {
        if (bantu->posisi.x == kepalaBaru.x && bantu->posisi.y == kepalaBaru.y) {
            if (!makan && bantu == ular.tail) {
                break;
            }
            return false;
        }
        bantu = bantu->next;
    }
    tambahKepala(ular, kepalaBaru);
    if (makan) {
        skor += 10;
        buatMakanan(ular, makanan);
    } else {
        hapusEkor(ular);
    }
    return true;
}

void tampilkanArena(Ular ular, Titik makanan, int skor, string nama) {
    cout << "\n========================================\n";
    cout << "Pemain: " << nama << " | Skor: " << skor << " | Panjang ular: " << ular.panjang;
    cout << "\n========================================\n";
    for (int y = 0; y < TINGGI_ARENA; y++) {
        for (int x = 0; x < LEBAR_ARENA; x++) {
            Titik posisiSekarang;
            posisiSekarang.x = x;
            posisiSekarang.y = y;

            if (ular.head != nullptr && ular.head->posisi.x == x && ular.head->posisi.y == y) {
                cout << "O";
            } else if (posisiAdaDiUlar(ular, posisiSekarang)) {
                cout << "o";
            } else if (makanan.x == x && makanan.y == y) {
                cout << "*";
            } else {
                cout << ".";
            }
            cout << " ";
        }
        cout << endl;
    }
    cout << "\nO = Kepala ular\n";
    cout << "o = Tubuh ular\n";
    cout << "* = Makanan\n";
}

void buatLeaderboard(Leaderboard& board) {
    board.root = nullptr;
}

void tambahSkor(Leaderboard& board, string nama, int skor) {
    NodeSkor* nodeBaru = new NodeSkor;
    nodeBaru->data.nama = nama;
    nodeBaru->data.skor = skor;
    nodeBaru->kiri = nullptr;
    nodeBaru->kanan = nullptr;

    if (board.root == nullptr) {
        board.root = nodeBaru;
        return;
    }
    NodeSkor* bantu = board.root;
    while (true) {
        if (skor > bantu->data.skor) {
            if (bantu->kiri == nullptr) {
                bantu->kiri = nodeBaru;
                return;
            }
            bantu = bantu->kiri;
        } else {
            if (bantu->kanan == nullptr) {
                bantu->kanan = nodeBaru;
                return;
            }
            bantu = bantu->kanan;
        }
    }
}

void cariSkor(NodeSkor* root, string nama, int& nomor, bool& ditemukan) {
    if (root == nullptr) {
        return;
    }
    cariSkor(root->kiri, nama, nomor, ditemukan);
    if (root->data.nama == nama) {
        cout << "Peringkat #" << nomor << " - "
             << root->data.nama << " (" << root->data.skor << " poin)\n";
        ditemukan = true;
    }
    nomor++;
    cariSkor(root->kanan, nama, nomor, ditemukan);
}

void tampilkanLeaderboard(NodeSkor* root, int& nomor) {
    if (root == nullptr) {
        return;
    }
    tampilkanLeaderboard(root->kiri, nomor);
    cout << nomor << ". " << root->data.nama << " - " << root->data.skor << " poin\n";
    nomor++;
    tampilkanLeaderboard(root->kanan, nomor);
}

void hapusLeaderboard(NodeSkor* root) {
    if (root == nullptr) {
        return;
    }
    hapusLeaderboard(root->kiri);
    hapusLeaderboard(root->kanan);
    delete root;
}

void simpanSkor(Leaderboard& board, string nama, int skor) {
    tambahSkor(board, nama, skor);
}

void menuLeaderboard(Leaderboard board) {
    cout << "\n====================================\n";
    cout << "             LEADERBOARD\n";
    cout << "====================================\n";
    if (board.root == nullptr) {
        cout << "Belum ada data skor pemain.\n";
        return;
    }
    int nomor = 1;
    tampilkanLeaderboard(board.root, nomor);
}

bool namaSudahAda(NodeSkor* root, string nama) {
    if (root == nullptr) {
        return false;
    }
    if (root->data.nama == nama) {
        return true;
    }
    return namaSudahAda(root->kiri, nama) || namaSudahAda(root->kanan, nama);
}
