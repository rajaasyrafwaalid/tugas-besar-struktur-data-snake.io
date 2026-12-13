#include "tubes.h"

#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

void bersihkanInput() {
    cin.clear();
    cin.ignore(1000, '\n');
}

void mulaiPermainan(Leaderboard& board) {
    Ular ular;
    Titik kepalaAwal;
    kepalaAwal.x = LEBAR_ARENA / 2;
    kepalaAwal.y = TINGGI_ARENA / 2;

    Titik makanan;
    int skor = 0;
    char arah = 'D';
    string nama;

    while (true) {
        cout << "\nMasukkan nama pemain: ";
        getline(cin, nama);
        if (nama.empty()) {
            nama = "Pemain";
        }
        if (namaSudahAda(board.root, nama)) {
            cout << "Nama " << nama << " sudah digunakan! Silakan pakai nama lain.\n";
        } else {
            break;
        }
    }

    buatUlar(ular, kepalaAwal);
    buatMakanan(ular, makanan);

    bool permainanBerjalan = true;
    while (permainanBerjalan) {
        tampilkanArena(ular, makanan, skor, nama);
        cout << "\nKontrol:\n";
        cout << "W = Atas\nA = Kiri\nS = Bawah\nD = Kanan\n";
        cout << "Masukkan arah (W/A/S/D) atau Q untuk keluar: ";

        char input;
        cin >> input;
        bersihkanInput();

        if (input >= 'a' && input <= 'z') {
            input = input - 'a' + 'A';
        }
        if (input == 'Q') {
            cout << "\nPermainan dihentikan pemain.\n";
            break;
        }
        if (input != 'W' && input != 'A' && input != 'S' && input != 'D') {
            cout << "Input tidak valid!\n";
            continue;
        }
        if ((arah == 'W' && input == 'S') || (arah == 'S' && input == 'W') ||
            (arah == 'A' && input == 'D') || (arah == 'D' && input == 'A')) {
            cout << "Ular tidak dapat berbalik langsung!\n";
            continue;
        }

        arah = input;
        if (!gerakkanUlar(ular, arah, makanan, skor)) {
            cout << "\nGAME OVER!\n";
            cout << "Ular menabrak dinding atau tubuh sendiri.\n";
            permainanBerjalan = false;
        }
    }

    cout << "\n================================\n";
    cout << "          HASIL PERMAINAN\n";
    cout << "================================\n";
    cout << "Nama pemain : " << nama << endl;
    cout << "Skor akhir  : " << skor << endl;
    simpanSkor(board, nama, skor);
    cout << "Skor berhasil disimpan!\n";
    hapusSemuaUlar(ular);
}

int main() {
    srand(time(0));
    Leaderboard board;
    buatLeaderboard(board);

    int pilihan = -1;
    string nama;
    int skor;
    int nomor;
    bool ditemukan;

    do {
        cout << "\n====================================\n";
        cout << "             GAME SNAKE.IO\n";
        cout << "====================================\n";
        cout << "1. Mulai Permainan\n";
        cout << "2. Lihat Leaderboard\n";
        cout << "3. Tambah Data Pemain\n";
        cout << "4. Cari Data Pemain\n";
        cout << "0. Keluar\n";
        cout << "====================================\n";
        cout << "Pilih menu: ";

        cin >> pilihan;
        if (cin.fail()) {
            bersihkanInput();
            cout << "Input harus berupa angka!\n";
            pilihan = -1;
            continue;
        }
        bersihkanInput();

        switch (pilihan) {
            case 1:
                mulaiPermainan(board);
                break;
            case 2:
                menuLeaderboard(board);
                break;
            case 3:
                while (true) {
                    cout << "\nMasukkan nama pemain: ";
                    getline(cin, nama);
                    if (nama.empty()) {
                        nama = "Pemain";
                    }
                    if (namaSudahAda(board.root, nama)) {
                        cout << "Nama " << nama << " sudah digunakan! Silakan pakai nama lain.\n";
                    } else {
                        break;
                    }
                }
                cout << "Masukkan skor: ";
                cin >> skor;
                if (cin.fail() || skor < 0) {
                    bersihkanInput();
                    cout << "Skor tidak valid!\n";
                    break;
                }
                bersihkanInput();
                simpanSkor(board, nama, skor);
                cout << "Data berhasil ditambahkan!\n";
                break;
            case 4:
                if (board.root == nullptr) {
                    cout << "\nLeaderboard masih kosong!\n";
                    break;
                }
                cout << "\nMasukkan nama pemain yang dicari: ";
                getline(cin, nama);

                nomor = 1;
                ditemukan = false;
                cout << "\nHasil Pencarian:\n";
                cariSkor(board.root, nama, nomor, ditemukan);

                if (!ditemukan) {
                    cout << "Pemain dengan nama " << nama << " tidak ditemukan.\n";
                }
                break;
            case 0:
                cout << "\nTerima kasih telah bermain!\n";
                break;
            default:
                cout << "Pilihan tidak tersedia!\n";
        }
    } while (pilihan != 0);

    hapusLeaderboard(board.root);
    board.root = nullptr;
    return 0;
}
