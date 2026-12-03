#include "penyimpanan.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <sstream>
using namespace std;

// ---------------------- DATA GLOBAL -----------------------
const string FILE_BARANG    = "barang.txt";
const string FILE_TRANSAKSI = "transaksi.txt";

int kapasitasBarang    = 5;
int jumlahBarang       = 0;
Barang* daftarBarang   = new Barang[kapasitasBarang];

int kapasitasTransaksi   = 5;
int jumlahTransaksi      = 0;
Transaksi* daftarTransaksi = new Transaksi[kapasitasTransaksi];

// ------ UTILITAS TAMPILAN ------

void garis(char c = '=', int n = 50) {
    cout << string(n, c) << endl;
}

void judul(const string& teks) {
    garis();
    int pad = (50 - (int)teks.size()) / 2;
    if (pad < 0) pad = 0;
    cout << string(pad, ' ') << teks << endl;
    garis();
    cout << endl;
}

void tunggu() {
    cout << "\nTekan Enter untuk kembali ke menu...";
    string s;
    getline(cin, s);
}

string potong(const string& s, size_t n) {
    return (s.size() > n) ? s.substr(0, n) : s;
}

// ------- TAMPILAN TABEL -------
void garisTabelBarang() {
    cout << "+---------+-------------+----------+\n";
}

void tampilkanTabelBarang() {
    garisTabelBarang();
    cout << "| Kode    | Nama Barang | Stok     |\n";
    garisTabelBarang();
    for (int i = 0; i < jumlahBarang; i++) {
        const Barang& b = daftarBarang[i];
        cout << "| " << left << setw(7) << potong(b.kode, 7)
             << " | " << setw(11) << potong(b.nama, 11)
             << " | " << setw(8) << b.stokTotal
             << " |\n";
    }
    garisTabelBarang();
}

// ------ TAMPILAN INVENTARIS ------
void tampilkanInventaris(){
    judul("DATA INVENTARIS");

    if (jumlahBarang == 0){
        cout << "Belum ada data barang.\n";
        return;
    }

    tampilkanTabelBarang();
}

// ------- ARRAY DINAMIS -------
void perbesarBarang() {
    int kapasitasBaru = kapasitasBarang * 2;
    Barang* temp = new Barang[kapasitasBaru];
    for (int i = 0; i < jumlahBarang; i++) temp[i] = daftarBarang[i];
    delete[] daftarBarang;
    daftarBarang = temp;
    kapasitasBarang = kapasitasBaru;
}

void perbesarTransaksi() {
    int kapasitasBaru = kapasitasTransaksi * 2;
    Transaksi* temp = new Transaksi[kapasitasBaru];
    for (int i = 0; i < jumlahTransaksi; i++) temp[i] = daftarTransaksi[i];
    delete[] daftarTransaksi;
    daftarTransaksi = temp;
    kapasitasTransaksi = kapasitasBaru;
}

// ----- TAMBAH BARANG -----
void tambahBarang(){
    judul("TAMBAH BARANG");

    string kode;
    while(true){
        cout << "Kode Barang     : ";
        getline(cin >> ws, kode); // ws membersihkan sisa enter/spasi sebelumnya

        // Cek apakah kode kosong
        if(kode.empty()){
            cout << "[!] Kode barang tidak boleh kosong!\n";
            continue;
        }

        bool duplikatKode = false;

        for(int i = 0; i < jumlahBarang; i++){
            if (daftarBarang[i].kode == kode){
                duplikatKode = true;
                break;
            }
        }

        if (duplikatKode == true){
            cout << "[!] Kode barang sudah ada!\n";
            continue;
        } else {
            break;
        }
    }

    Barang b;
    b.kode = kode;

    cout << "Nama Barang     : ";
    getline(cin >> ws, b.nama);

    string inputStok;
    while(true){
        cout << "Stok Total      : ";
        getline(cin >> ws, inputStok);

        stringstream ss(inputStok);
        int angka;
        char sisa;

        if((ss >> angka) && !(ss >> sisa) && angka >= 1){
            b.stokTotal = angka;
            break;
        } else {
            cout << "[!] Stok harus berupa angka bulat minimal 1!\n";
        }
    }

    if (jumlahBarang == kapasitasBarang) perbesarBarang();
    daftarBarang[jumlahBarang++] = b;

    simpanData();
    cout << "\n[OK] Barang berhasil ditambahkan.\n";
}

// ----- HAPUS BARANG ----
bool sedangDipinjam(string kodeCari) {
    for (int i = 0; i < jumlahTransaksi; i++) {
        if (daftarTransaksi[i].kodeBarang == kodeCari) { 
            return true; 
        }
    }
    return false;
}

void hapusbarang(){
    judul("HAPUS BARANG");

    garisTabelBarang();
    cout << "| Kode    | Nama Barang | Stok     |\n";
    garisTabelBarang();
    for (int i = 0; i < jumlahBarang; i++) {
        const Barang& b = daftarBarang[i];
        cout << "| " << left << setw(7) << potong(b.kode, 7)
             << " | " << setw(11) << potong(b.nama, 11)
             << " | " << setw(8) << b.stokTotal
             << " |\n";
    }
    garisTabelBarang();

    if(jumlahBarang == 0){
        cout << "Belum ada barang yang ditambahkan.\n";
        return;
    }

    string kode;
    cout << "Masukkan kode barang yang akan di hapus     :";
    getline(cin >> ws, kode);

    int indeks = -1;
    for (int i = 0; i < jumlahBarang; i++){
        if (daftarBarang[i].kode == kode){
            indeks = i;
            break;
        }
    }

    // Jika tidak ditemukan
    if (indeks == -1) {
        cout << "[!] Barang dengan kode \"" << kode << "\" tidak ditemukan.\n";
        return;
    }

    if (sedangDipinjam(kode)) {
        cout << "\n[!] GAGAL: Barang \"" << daftarBarang[indeks].nama 
             << "\" (" << kode << ") tidak dapat dihapus karena masih tercatat di transaksi/peminjaman!\n";
        return;
    }

    // Tampilkan detail barang & minta konfirmasi
    cout << "\nData Barang Ditemukan:\n";
    cout << "Kode       : " << daftarBarang[indeks].kode << endl;
    cout << "Nama       : " << daftarBarang[indeks].nama << endl;
    cout << "Stok Total : " << daftarBarang[indeks].stokTotal << endl;

    string konfirmasi;
    cout << "\nYakin ingin menghapus barang ini? (y/n) : ";
    getline(cin >> ws, konfirmasi);

    if (konfirmasi == "y" || konfirmasi == "Y") {
        // Geser elemen dari kanan ke kiri untuk menimpa data yang dihapus
        for (int i = indeks; i < jumlahBarang - 1; i++) {
            daftarBarang[i] = daftarBarang[i + 1];
        }

        // Kurangi jumlah barang
        jumlahBarang--;

        simpanData();

        cout << "\n[OK] Barang berhasil dihapus.\n";
    } else {
        cout << "\n[i] Penghapusan dibatalkan.\n";
    }
}

// ----- PEMINJAMAN -----
bool tampilkanBarangTersedia(){
    judul("BARANG YANG TERSEDIA");

    bool adaBarang = false;

    for (int i = 0; i < jumlahBarang; i++){
        if (daftarBarang[i].stokTotal > 0) {
            cout << "Kode: " << daftarBarang[i].kode
                 << " | Nama: " << daftarBarang[i].nama
                 << " | Stok: " << daftarBarang[i].stokTotal
                 << " unit\n";

            adaBarang = true;
        }
    }

    if (!adaBarang){
        cout << "Tidak ada barang yang tersedia saat ini.\n";
    }

    return adaBarang;
}

void peminjamanBarang(){

    if(!tampilkanBarangTersedia()){
        return;
    }

    string kode;
    int indeks = -1;

    while(true){
        cout << "Kode barang yang akan dipinjam     : ";
        getline(cin >> ws, kode);

        if (kode.empty()){
            cout << "[!] Kode barang tidak sesuai!\n";
            continue;
        }

        for (int i = 0; i < jumlahBarang; i++){
            if (daftarBarang[i].kode == kode){
                indeks = i;
                break;
            }
        }
        
        if (indeks != -1) {
            break;
        } else {
            cout << "[!] Kode barang tidak ditemukan!\n";
        }
    }

        if (daftarBarang[indeks].stokTotal <= 0) {
            cout << "\n[Info] Barang '" << daftarBarang[indeks].nama << "' tidak memiliki stok tersedia.\n";
                return;
        }

        cout << "\nNama Barang   : " << daftarBarang[indeks].nama << "\n";
        cout << "Stok Tersedia : " << daftarBarang[indeks].stokTotal << " unit\n";

        Transaksi t;
        t.kodeTransaksi = "TRX-" + to_string(jumlahTransaksi + 1);
        t.kodeBarang    = daftarBarang[indeks].kode;

        cout << "Nama Peminjam : ";
        getline(cin >> ws, t.namaPeminjam);

        cout << "NIM           : ";
        getline(cin >> ws, t.nim);

    while(true){
        string inputJumlah;
        int jumlahPinjam = 0;
        bool angkaValid = true;

        cout << "Masukkan jumlah yang ingin dipinjam : ";
        getline(cin >> ws, inputJumlah);

        for (size_t j = 0; j < inputJumlah.length(); j++) {
            if (inputJumlah[j] < '0' || inputJumlah[j] > '9') {
                angkaValid = false;
                break;
            }
        }

        if (!angkaValid || inputJumlah.empty()) {
            cout << "[Error] Input harus berupa angka!\n";
            continue;
        }

        for (size_t j = 0; j < inputJumlah.length(); j++) {
            jumlahPinjam = jumlahPinjam * 10 + (inputJumlah[j] - '0');
        }

        if (jumlahPinjam > 0 && jumlahPinjam <= daftarBarang[indeks].stokTotal) {
            // Kurangi stok barang
            daftarBarang[indeks].stokTotal -= jumlahPinjam;

            // Lengkapi & simpan data transaksi
            t.stok = jumlahPinjam;
            t.status = "Dipinjam";

            if (jumlahTransaksi == kapasitasTransaksi) perbesarTransaksi();
            daftarTransaksi[jumlahTransaksi++] = t;

            // Simpan ke barang.txt dan transaksi.txt
            simpanData();

            cout << "\n[Sukses] Peminjaman berhasil diproses! (Kode: " << t.kodeTransaksi << ")\n";
            cout << "Stok '" << daftarBarang[indeks].nama << "' sekarang: "
                 << daftarBarang[indeks].stokTotal << " unit.\n";
            break;
        } else {
            cout << "[Error] Jumlah tidak valid! Stok tersedia hanya "
                 << daftarBarang[indeks].stokTotal << " unit.\n";
        }
    }
}

// ------ PENGEMBALIAN -----
bool tampilkanBarangDipinjam(){
    judul("BARANG YANG DIPINJAM");

    bool adaDipinjam = false;

    for (int i = 0; i < jumlahTransaksi; i++){
        if (daftarTransaksi[i].status == "Dipinjam"){
            cout << "Kode: " << daftarTransaksi[i].kodeTransaksi
                 << " | Nama: " << daftarTransaksi[i].namaPeminjam
                 << " | Nim: " << daftarTransaksi[i].nim
                 << " | Stok: " << daftarTransaksi[i].stok << " unit"
                 << " | Status: " << daftarTransaksi[i].status
                 << "\n";

            adaDipinjam = true;
        }
    }

    if (!adaDipinjam){
        cout << "Tidak ada peralatan yang sedang dipinjam saat ini.\n";
    }

    return adaDipinjam;
}

void pengembalianBarang(){

    if(!tampilkanBarangDipinjam()){
        return;
    }

    string kode;
    int indeks = -1;

    while(true){
        cout << "Kode transaksi yang akan di kembalikan     : ";
        getline(cin >> ws, kode);

        if (kode.empty()){
            cout << "[!] Kode barang tidak sesuai!\n";
            continue;
        }

        for (int i = 0; i < jumlahTransaksi; i++){
            if (daftarTransaksi[i].kodeTransaksi == kode && daftarTransaksi[i].status == "Dipinjam"){
                indeks = i;
                break;
            }
        }

        if (indeks != -1){
            break;
        } else {
            cout << "[!] Kode barang tidak ditemukan!\n";
        }
    }

    cout << "\nPeminjam        : " << daftarTransaksi[indeks].namaPeminjam
         << " (" << daftarTransaksi[indeks].nim << ")\n";
    cout << "Kode Barang     : " << daftarTransaksi[indeks].kodeBarang << "\n";
    cout << "Sedang Dipinjam : " << daftarTransaksi[indeks].stok << " unit\n";

    int jumlahKembali = 0;
    while (true) {
        string inputJumlah;
        cout << "Masukkan jumlah yang dikembalikan       : ";
        getline(cin >> ws, inputJumlah);

        stringstream ss(inputJumlah);
        char sisa;
        if ((ss >> jumlahKembali) && !(ss >> sisa)) {
            if (jumlahKembali > 0 && jumlahKembali <= daftarTransaksi[indeks].stok) {
                break;
            } else {
                cout << "[!] Jumlah tidak valid (minimal 1, maksimal "
                     << daftarTransaksi[indeks].stok << " unit).\n";
            }
        } else {
            cout << "[!] Masukkan angka bulat yang valid.\n";
        }
    }

    string kodeBrg = daftarTransaksi[indeks].kodeBarang;
    for (int i = 0; i < jumlahBarang; i++) {
        if (daftarBarang[i].kode == kodeBrg) {
            daftarBarang[i].stokTotal += jumlahKembali;
            break;
        }
    }

    daftarTransaksi[indeks].stok -= jumlahKembali;
    if (daftarTransaksi[indeks].stok == 0) {
        daftarTransaksi[indeks].status = "Kembali";
    }

    simpanData();

    cout << "\n[Sukses] Pengembalian berhasil diproses!\n";
    cout << "Barang (" << kodeBrg << ") sejumlah " << jumlahKembali << " unit telah dikembalikan.\n";

}

// ------ MENU UTAMA ------
void tampilkanMenu() {
    garis();
    cout << "       SISTEM INVENTARIS LABORATORIUM\n";
    garis();
    cout << "\n  LAB INVENTORY MANAGEMENT SYSTEM\n\n";
    cout << "  1. Tambah Barang\n";
    cout << "  2. Hapus Barang\n";
    cout << "  3. Tampilkan Inventaris\n";
    cout << "  4. Peminjaman Barang\n";
    cout << "  5. Pengembalian Barang\n";
    cout << "  0. Keluar\n\n";
    garis('-');
}

int main(){
    muatData();
    string inputMenu;
    int pilihan = -1;
    do {
        tampilkanMenu();
        while(true){
        cout << "Pilih Menu [0-5]     : ";
        getline(cin >> ws, inputMenu);

        stringstream ss(inputMenu);
        char sisa;
        if ((ss >> pilihan) && !(ss >> sisa) && pilihan >= 0 && pilihan <= 5) {
                break;
            }
            cout << "[!] Pilihan tidak valid. Masukkan angka 0 - 5.\n";
        }

        cout << endl;

        switch (pilihan){
            case 1: tambahBarang();         tunggu(); break;
            case 2: hapusbarang();          tunggu(); break;
            case 3: tampilkanInventaris();  tunggu(); break;
            case 4: peminjamanBarang();     tunggu(); break;
            case 5: pengembalianBarang();   tunggu(); break;
            case 0: cout << "Data tersimpan. Terima kasih.\n"; break;
            default:
                cout << " [!] Menu tidak tersedia.\n";
                tunggu();
        }
        cout << endl;
    } while (pilihan != 0);

    delete[] daftarBarang;
    delete[] daftarTransaksi;
    return 0;
}