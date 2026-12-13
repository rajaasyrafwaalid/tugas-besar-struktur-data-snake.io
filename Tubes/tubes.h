#ifndef TUBES_H
#define TUBES_H

#include <string>
using namespace std;

const int LEBAR_ARENA = 20;
const int TINGGI_ARENA = 12;

struct Titik {
    int x;
    int y;
};

struct NodeUlar {
    Titik posisi;
    NodeUlar* next;
};

struct Ular {
    NodeUlar* head;
    NodeUlar* tail;
    int panjang;
};

struct DataSkor {
    string nama;
    int skor;
};

struct NodeSkor {
    DataSkor data;
    NodeSkor* kiri;
    NodeSkor* kanan;
};

struct Leaderboard {
    NodeSkor* root;
};

void buatUlar(Ular& ular, Titik kepalaAwal);
void tambahKepala(Ular& ular, Titik posisiBaru);
void hapusEkor(Ular& ular);
bool posisiAdaDiUlar(Ular ular, Titik posisi);
void hapusSemuaUlar(Ular& ular);

bool gerakkanUlar(Ular& ular, char arah, Titik& makanan, int& skor);
bool posisiValid(Titik posisi);
void buatMakanan(Ular ular, Titik& makanan);
void tampilkanArena(Ular ular, Titik makanan, int skor, string nama);

void buatLeaderboard(Leaderboard& board);
void tambahSkor(Leaderboard& board, string nama, int skor);
void cariSkor(NodeSkor* root, string nama, int& nomor, bool& ditemukan);
void tampilkanLeaderboard(NodeSkor* root, int& nomor);
void hapusLeaderboard(NodeSkor* root);
void simpanSkor(Leaderboard& board, string nama, int skor);
void menuLeaderboard(Leaderboard board);
bool namaSudahAda(NodeSkor* root, string nama);

#endif
