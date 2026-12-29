// kerangka_awal.cpp: kerangka tahap 1 tugas besar, netral tema. Ganti nama struct,
// ruang, menu, dan fungsi sesuai rancangan top-down milikmu; jangan menulis kode
// sebelum rancangan selesai. Semua fungsi stub; warning hilang saat fungsi dirinci.
// Pertemuan 15 Pemrograman Terstruktur.
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

const int MAKS = 50;                           // daya tampung larik
const string BERKAS = "menu.txt";               // ganti sesuai tema, misal aset.txt

// TODO rancangan bagian 2: satu kotak per catatan. Ganti nama dan ruangnya sesuai tema.
struct Menu {
    string nama;
    int stok;
    int terjual;
    double harga;
};

// Pembantu umum (dipakai dari banyak tempat)
int bacaBulat(string label, int bawah, int atas);

// TODO rancangan bagian 3 dan 4: satu prototipe per kotak pada bagan hierarki
void tampilkanMenu(const Menu daftar[], int jumlah);
void layaniPembeli(Menu daftar[], int jumlah);
void cetakRekap(const Menu daftar[], int jumlah);
void tambahMenu(Menu daftar[], int& jumlah);
void cariMenu(const Menu daftar[], int jumlah); 


// Berkas (Pertemuan 14): wajib ada di Pertemuan 16
int muatDaftar(Menu daftar[], string nama_berkas);
bool simpanDaftar(const Menu daftar[], int jumlah, string nama_berkas);

int main() {
    Menu daftar[MAKS];
    int jumlah = muatDaftar(daftar, BERKAS);
    cout << "=== Kedai Kopi Ulun ===\n";           // TODO: judul sesuai tema
    if (jumlah > 0) {
        cout << "Dimuat " << jumlah << " catatan dari " << BERKAS << ".\n";
    } else {
        cout << BERKAS << " belum ada; mulai dari daftar kosong.\n";
    }

    int pilihan = 0;
    do {
        cout << "\n1. lihat menu\n";                 // TODO: nama menu sesuai tema
        cout << "2. layani pembeli\n";
        cout << "3. Rekap Penjualan dan Terlaris\n";
        cout << "4. Tambah Menu Baru\n";
        cout << "5. Cari Menu\n";
        cout << "0. Simpan dan selesai\n";
        pilihan = bacaBulat("Pilihan", 0, 5);
        

        switch (pilihan) {
            case 1:
                tampilkanMenu(daftar, jumlah);
                break;
            case 2:
                layaniPembeli(daftar, jumlah);
                break;
            case 3: 
                cetakRekap(daftar, jumlah);
                break;             
            case 4:
                tambahMenu(daftar, jumlah);
                break;
            case 5:
                cariMenu(daftar, jumlah);
                break;
            default:
                if (simpanDaftar(daftar, jumlah, BERKAS)) {
                    cout << "Tersimpan " << jumlah << " catatan ke " << BERKAS
                         << ". Sampai jumpa.\n";
                } else {
                    cout << "Gagal menyimpan ke " << BERKAS << ".\n";
                }
        }
    } while (pilihan != 0);
    return 0;
}

// Pola Pertemuan 7 dan 11: bilangan bulat dalam rentang sampai sah, buang sisa baris.
int bacaBulat(string label, int bawah, int atas) {
    int nilai = 0;
    cout << label << " (" << bawah << " sampai " << atas << "): ";
    cin >> nilai;
    while (cin.fail() || nilai < bawah || nilai > atas) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Harus bilangan bulat " << bawah << " sampai " << atas
             << ". Coba lagi: ";
        cin >> nilai;
    }
    cin.ignore(1000, '\n');
    return nilai;
}

string bacaTeks(string label) {
    string teks;
    bool valid = false;
    do {
        cout << label << ": ";
        getline(cin, teks);
        if (teks.empty()) {
            cout << "Tidak boleh kosong. Coba lagi.\n";
        } else {
            valid = true;
        }
    } while (!valid);
    return teks;
}

// ---------- Stub: ganti satu per satu sesuai rencana tahap ----------
void tampilkanMenu(const Menu daftar[], int jumlah) {
    cout << "DAFTAR MENU\n";
    cout << "============\n";
    if (jumlah == 0) {
        cout << "Belum ada menu.\n";
        return;
    }
        for (int i = 0; i < jumlah; i++) {
            cout << (i + 1) << ". " << daftar[i].nama << " - Rp " << daftar[i].harga << " Stok: " << daftar[i].stok << ", Terjual: " << daftar[i].terjual << "\n";
    }
    
}
void layaniPembeli(Menu daftar[], int jumlah) {
    cout << "Layani Pembeli\n";
    if (jumlah == 0) {
        cout << "Belum ada menu yang bisa dibeli.\n";
        return;
    }
    tampilkanMenu(daftar, jumlah);
    int nomor = bacaBulat("Pilih nomor menu", 1, jumlah);
    int idx = nomor - 1;

    if (daftar[idx].stok == 0) {
        cout << "Maaf, stok " << daftar[idx].nama << " sedang habis.\n";
        return;
    }

    int beli = bacaBulat("Jumlah beli", 1, daftar[idx].stok);
    double total = daftar[idx].harga * beli;

    daftar[idx].stok -= beli;
    daftar[idx].terjual += beli;

    cout << fixed << setprecision(0);
    cout << "\n--- Struk Pembayaran ---\n";
    cout << "Menu      : " << daftar[idx].nama << "\n";
    cout << "Jumlah    : " << beli << " x Rp" << daftar[idx].harga << "\n";
    cout << "Total     : Rp" << total << "\n";
    cout << "Sisa stok : " << daftar[idx].stok << "\n";
}
void cetakRekap(const Menu daftar[], int jumlah) {
    cout << "Rekap Penjualan\n";
    if (jumlah == 0) {
        cout << "Belum ada data menu.\n";
        return;
    }
    double total_pendapatan = 0;
    int total_item = 0;
    int idx_terlaris = 0;

    for (int i = 0; i < jumlah; i++) {
        total_pendapatan += daftar[i].harga * daftar[i].terjual;
        total_item += daftar[i].terjual;
        if (daftar[i].terjual > daftar[idx_terlaris].terjual) {
            idx_terlaris = i;
        }
    }

    cout << fixed << setprecision(0);
    cout << "Total item terjual : " << total_item << "\n";
    cout << "Total pendapatan   : Rp" << total_pendapatan << "\n";
    if (total_item > 0) {
        cout << "Menu terlaris      : " << daftar[idx_terlaris].nama
             << " (" << daftar[idx_terlaris].terjual << " terjual)\n";
    } else {
        cout << "Menu terlaris      : belum ada penjualan\n";
    }
}
void tambahMenu(Menu daftar[], int& jumlah) {   
    cout << "Tambah Menu Baru\n";
    if (jumlah >= MAKS) {
        cout << "Daftar menu sudah penuh. Tidak bisa menambah menu baru.\n";
        return;
    }

    Menu m;
    m.nama = bacaTeks("Nama menu");
    m.harga = bacaBulat("Harga menu", 100, 1000000);
    m.stok = bacaBulat("Stok awal", 1, 1000);
    m.terjual = 0;

    daftar[jumlah] = m;
    jumlah++;
    cout << "Menu \"" << m.nama << "\" berhasil ditambahkan.\n";
}

void cariMenu(const Menu daftar[], int jumlah) {
    cout << "Cari Menu\n";
    if (jumlah == 0) {
        cout << "Belum ada menu.\n";
        return;
    }
    string dicari = bacaTeks("Nama menu yang dicari");
    bool ditemukan = false;
    for (int i = 0; i < jumlah; i++) {
        if (daftar[i].nama == dicari) {
            cout << "Ditemukan: " << daftar[i].nama << " - Rp" << daftar[i].harga
                 << ", Stok: " << daftar[i].stok << ", Terjual: " << daftar[i].terjual << "\n";
            ditemukan = true;
            break;
        }
    }
    if (!ditemukan) {
        cout << "Menu \"" << dicari << "\" tidak ditemukan.\n";
    }
}
int muatDaftar(Menu daftar[], string nama_berkas) {
    ifstream berkas(nama_berkas);
    if (!berkas) {
        return 0; // Berkas tidak ada, mulai dari daftar kosong
    }

    int jumlah = 0;
    while (jumlah < MAKS && berkas >> daftar[jumlah].harga) {
    berkas >> daftar[jumlah].stok >> daftar[jumlah].terjual;
    berkas.ignore();
    getline(berkas, daftar[jumlah].nama);
    jumlah++;
    }
    
    berkas.close();
    return jumlah;
}
bool simpanDaftar(const Menu daftar[], int jumlah, string nama_berkas) {
    ofstream berkas(nama_berkas);
    if (!berkas) {
        return false; // Gagal membuka berkas untuk menulis
    }

    for (int i = 0; i < jumlah; i++) {
    berkas << daftar[i].harga << " "
           << daftar[i].stok << " "
           << daftar[i].terjual << " "
           << daftar[i].nama << "\n";
    }
    berkas.close();
    return true;
}
