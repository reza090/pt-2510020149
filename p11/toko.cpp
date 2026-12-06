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
    cout << "\nNo  Barang            Harga  Stok\n";
    for (int i = 0; i < jumlah; i++) {
        cout << setw(2) << i + 1 << "  " << left << setw(14) << nama[i]
             << right << setw(7) << harga[i] << setw(6) << stok[i] << "\n";
    }
}

void tambahStok(const string nama[], const int harga[], int stok[], int jumlah) {
    tampilkanBarang(nama, harga, stok, jumlah);

    int nomor = bacaBulat("Nomor Barang (0 selesai)", 0, jumlah);
    if (nomor != 0) {
        int i = nomor - 1;                          // nomor menu 1..jumlah, indeks 0..jumlah-1
        int banyak = bacaBulat("Banyak", 1, 1000);
        stok[i] += banyak;
        cout << "Stok " << nama[i] << " ditambahkan.\n";
    } else {
        cout << "Tidak ada barang yang ditambah stoknya.\n";
    }
}

void jualBarang(const string nama[], const int harga[], int stok[], int terjual[], int jumlah) {
    int jual[MAKS_BARANG] = {};
    tampilkanBarang(nama, harga, stok, jumlah);

    int nomor = bacaBulat("Nomor Barang (0 selesai)", 0, jumlah);
    while (nomor != 0) {
        int i = nomor - 1;                          // nomor menu 1..jumlah, indeks 0..jumlah-1
        int sisa = stok[i] - jual[i];
        if (sisa == 0) {
            cout << "Stok " << nama[i] << " habis.\n";
        } else {
            cout << "Sisa " << nama[i] << ": " << sisa << "\n";
            int banyak = bacaBulat("Banyak", 1, sisa);
            jual[i] += banyak;
            terjual[i] += banyak;
        }
        nomor = bacaBulat("Nomor Barang (0 selesai)", 0, jumlah);
    }

    int total = hitungCetakNota(nama, harga, jual, jumlah);
    if (total > 0) {
        for (int i = 0; i < jumlah; i++) {
            stok[i] -= jual[i];
        }
    }
}
 

// Pembacaan aman bilangan bulat dalam rentang bawah..atas (pola Pertemuan 7 dan 9).
int bacaBulat(string label, int bawah, int atas) {
    int n = 0;
    cout << label << ": ";
    cin >> n;
    while (cin.fail() || n < bawah || n > atas) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Harus bilangan bulat " << bawah << " sampai " << atas << ". " << label << ": ";
        cin >> n;
    }
    return n;
}

int hitungCetakNota(const string nama[], const int harga[], const int beli[], int jumlah) {
    int total = 0;
    cout << "\n--- Nota ---\n";
    for (int i = 0; i < jumlah; i++) {
        if (beli[i] > 0) {
            cout << left << setw(14) << nama[i] << right << setw(3) << beli[i]
                 << " x " << setw(6) << harga[i] << " = " << setw(7) << beli[i] * harga[i] << "\n";
            total += beli[i] * harga[i];
        }
    }
    if (total == 0) {
        cout << "Tidak ada pembelian.\n";
    } else {
        cout << "Total            : " << total << "\n";
    }
    return total;
}

// Rekap seluruh penjualan sejak kasir dibuka, termasuk menu terlaris.
void cetakRekap(const string nama[], const int harga[], const int terjual[], int jumlah) {
    int total = 0;
    int porsi = 0;
    cout << "\n--- Rekap Penjualan ---\n";
    for (int i = 0; i < jumlah; i++) {
        if (terjual[i] > 0) {
            cout << left << setw(14) << nama[i] << right << setw(4) << terjual[i]
                 << " x " << setw(6) << harga[i] << " = " << setw(7) << terjual[i] * harga[i] << "\n";
            total += terjual[i] * harga[i];
            porsi += terjual[i];
        }
    }
    cout << "Total pendapatan : " << total << "\n";
    if (porsi == 0) {
        cout << "Belum ada penjualan.\n";
    }
}