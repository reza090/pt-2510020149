#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

const int MAKS_BARANG = 10;

// Tingkat 1: tiga sub-masalah utama yang dipanggil main
void tampilkanBarang(const string nama[], const int harga[], const int stok[], int jumlah);
void tambahStok(const string nama[], const int harga[], int stok[], int jumlah);
void jualBarang(const string nama[], const int harga[], int stok[], int terjual[], int jumlah);

// Tingkat 2: fungsi pembantu yang dipakai tingkat 1 (bacaBulat juga dipakai main)
int bacaBulat(string label, int bawah, int atas);
int hitungCetakNota(const string nama[], const int harga[], const int beli[], int jumlah);
void cetakRekap(const string nama[], const int harga[], const int terjual[], int jumlah);

int main() {
    string nama[MAKS_BARANG] = {
        "Beras 5kg", "Minyak Goreng", "Gula Pasir", "Telur Ayam", "Kopi Bubuk", "Mie Instan"
    };
    int harga[MAKS_BARANG] = {68000, 18000, 16000, 28000, 15000, 3500};
    int stok[MAKS_BARANG] = {15, 20, 25, 30, 18, 50};
    int terjual[MAKS_BARANG] = {};
    int jumlah_barang = 6;

    int pilihan = 0;
    do {
        cout << "\n=== Sistem Manajemen & Kasir Toko ===\n";
        cout << "1. Lihat daftar barang\n";
        cout << "2. Barang masuk (tambah stok)\n";
        cout << "3. Jual barang\n";
        cout << "4. Rekap pendapatan\n";
        cout << "0. Selesai\n";
        pilihan = bacaBulat("Pilihan", 0, 4);

        switch (pilihan) {
            case 1:
                tampilkanBarang(nama, harga, stok, jumlah_barang);
                break;
            case 2:
                tambahStok(nama, harga, stok, jumlah_barang);
                break;
            case 3:
                jualBarang(nama, harga, stok, terjual, jumlah_barang);
                break;
            case 4:
                cetakRekap(nama, harga, terjual, jumlah_barang);
                break;
            default:
                cout << "Program toko ditutup. Terima kasih.\n";
        }
    } while (pilihan != 0);

    return 0;
}

// --- STUB FUNGSI (Rinci satu per satu pada Tahap 2 dan Tahap 3) ---

void tampilkanBarang(const string nama[], const int harga[], const int stok[], int jumlah) {
    cout << "[belum dirinci] tampilkanBarang\n";
}

void tambahStok(const string nama[], const int harga[], int stok[], int jumlah) {
    cout << "[belum dirinci] tambahStok\n";
}

void jualBarang(const string nama[], const int harga[], int stok[], int terjual[], int jumlah) {
    cout << "[belum dirinci] jualBarang\n";
}

int bacaBulat(string label, int bawah, int atas) {
    int n = 0;
    cout << label << ": ";
    cin >> n;
    return n;
}

int hitungCetakNota(const string nama[], const int harga[], const int beli[], int jumlah) {
    cout << "[belum dirinci] hitungCetakNota\n";
    return 0;
}

void cetakRekap(const string nama[], const int harga[], const int terjual[], int jumlah) {
    cout << "[belum dirinci] cetakRekap\n";
}