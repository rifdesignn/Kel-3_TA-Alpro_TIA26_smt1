#pragma once
#include <string>
using namespace std;

struct Barang {
    string kode;
    string nama;
    int stokTotal;
};

struct Transaksi {
    string kodeTransaksi;
    string kodeBarang;
    string namaPeminjam;
    string nim;
    int stok;
    string status;
};

// Menghubungkan variabel global yang ada di main.cpp
extern const string FILE_BARANG;
extern const string FILE_TRANSAKSI;

extern int kapasitasBarang;
extern int jumlahBarang;
extern Barang* daftarBarang;

extern int kapasitasTransaksi;
extern int jumlahTransaksi;
extern Transaksi* daftarTransaksi;

// Deklarasi fungsi (implementasinya ada di penyimpanan.cpp & main.cpp)
void perbesarBarang();
void perbesarTransaksi();
void simpanData();
void muatData();