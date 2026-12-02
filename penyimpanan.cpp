#include "penyimpanan.h"
#include <fstream>
#include <cstdlib>

using namespace std;

int pisah(const string& baris, string hasil[], int maks) {
    int jumlahKolom = 0;
    string sementara = "";

    for (size_t i = 0; i < baris.length(); i++) {
        if (baris[i] == '|') {
            if (jumlahKolom < maks) hasil[jumlahKolom++] = sementara;
            sementara = "";
        } else {
            sementara += baris[i];
        }
    }
    if (jumlahKolom < maks) hasil[jumlahKolom++] = sementara;
    return jumlahKolom;
}

void simpanData() {
    // 1. Simpan 3 kolom data Barang (kode|nama|stokTotal)
    ofstream fb(FILE_BARANG.c_str());
    if (fb.is_open()) {
        for (int i = 0; i < jumlahBarang; i++) {
            const Barang& b = daftarBarang[i];
            fb << b.kode << '|' 
               << b.nama << '|' 
               << b.stokTotal << '\n';
        }
        fb.close();
    }

    // 2. Simpan 6 kolom data Transaksi
    ofstream ft(FILE_TRANSAKSI.c_str());
    if (ft.is_open()) {
        for (int i = 0; i < jumlahTransaksi; i++) {
            const Transaksi& t = daftarTransaksi[i];
            ft << t.kodeTransaksi << '|' 
               << t.kodeBarang << '|' 
               << t.namaPeminjam << '|' 
               << t.nim << '|' 
               << t.stok << '|' 
               << t.status << '\n';
        }
        ft.close();
    }
}

void muatData() {
    string baris, p[8];

    // 1. Muat Data Barang (3 kolom)
    ifstream fb(FILE_BARANG.c_str());
    if (fb.is_open()) {
        jumlahBarang = 0;
        while (getline(fb, baris)) {
            if (pisah(baris, p, 8) != 3) continue;
            if (jumlahBarang == kapasitasBarang) perbesarBarang();

            Barang& b = daftarBarang[jumlahBarang++];
            b.kode      = p[0];
            b.nama      = p[1];
            b.stokTotal = atoi(p[2].c_str());
        }
        fb.close();
    }

    // 2. Muat Data Transaksi (6 kolom)
    ifstream ft(FILE_TRANSAKSI.c_str());
    if (ft.is_open()) {
        jumlahTransaksi = 0;
        while (getline(ft, baris)) {
            if (pisah(baris, p, 8) != 6) continue;
            if (jumlahTransaksi == kapasitasTransaksi) perbesarTransaksi();

            Transaksi& t = daftarTransaksi[jumlahTransaksi++];
            t.kodeTransaksi = p[0];
            t.kodeBarang    = p[1];
            t.namaPeminjam  = p[2];
            t.nim           = p[3];
            t.stok        = atoi(p[4].c_str());
            t.status        = p[5];
        }
        ft.close();
    }
}