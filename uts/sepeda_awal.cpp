// UTS Praktikum Paket C: Sewa Sepeda Kampus.
// Lengkapi TODO 1 sampai TODO 6 sesuai lembar soal. Bagian yang sudah ada jangan diubah kecuali diminta.
// Bangun dengan baseline kelas; program harus bebas warning. Uji dengan: ./sepeda < contoh_masukan.txt
#include <cctype>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

int main() {
    const int TARIF_AWAL_BIASA = 3000;
    const int TARIF_LANJUT_BIASA = 2000;
    const int MAKS_BIASA = 15000;
    const int TARIF_AWAL_LISTRIK = 8000;
    const int TARIF_LANJUT_LISTRIK = 5000;
    const int MAKS_LISTRIK = 40000;

    int jumlah = 0;
    cout << "=== Sewa Sepeda Kampus ===\n";
    cout << "Jumlah penyewaan: ";
    cin >> jumlah;
    while (cin.fail() || jumlah < 1) {           // contoh pembacaan aman; pakai pola ini untuk durasi
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Harus bilangan bulat paling sedikit 1. Jumlah penyewaan: ";
        cin >> jumlah;
    }
    cin.ignore(1000, '\n');

    cout << fixed << setprecision(2);

    int total = 0;
    int banyak_biasa = 0;
    int banyak_listrik = 0;
    int biaya_tertinggi = -1;
    string nama_tertinggi;

    // TODO 5a: deklarasikan penampung biaya tertinggi (mulai -1) dan nama penyewanya.
    // int biaya_tertinggi = -1;
    // string nama_tertinggi;

    for (int i = 1; i <= jumlah; i++) {
        string nama;
        char jenis = ' ';
        int durasi = 0;

        cout << "\n--- Penyewaan ke-" << i << " dari " << jumlah << " ---\n";

        // TODO 1: baca nama dengan getline sampai sah (tidak kosong dan bukan hanya spasi),
        //         lalu ubah semua hurufnya menjadi huruf besar. Pesan penolakan: "Nama tidak boleh kosong."
        cout << "Nama penyewa : ";
        getline(cin, nama);

        // TODO 2: baca jenis (char), jadikan huruf besar, ulangi selama bukan 'B' atau 'L'.
        //         Pesan penolakan: "Hanya B (biasa) atau L (listrik). Jenis (B/L): "
        cout << "Jenis (B/L): ";
        cin >> jenis;

        // TODO 3: baca durasi dengan aman (bilangan bulat 1 sampai 12), pola seperti jumlah di atas.
        //         Pesan penolakan: "Harus bilangan bulat 1 sampai 12. Durasi (jam): "
        cout << "Durasi (jam, 1-12): ";
        cin >> durasi;
        cin.ignore(1000, '\n');

        // TODO 4: hitung biaya dan tentukan nama_jenis ("Biasa" atau "Listrik"):
        //         biaya = tarif awal + (durasi - 1) * tarif lanjut, lalu dibatasi tarif maksimum jenisnya.
        //         Tambah banyak_biasa atau banyak_listrik.
        int biaya = 0;
        string nama_jenis;

        cout << "  " << left << setw(16) << nama << setw(8) << nama_jenis
             << right << setw(4) << durasi << " jam" << setw(9) << biaya << "\n";

        total += biaya;
        // TODO 5b: perbarui biaya tertinggi dan nama penyewanya bila biaya ini lebih tinggi.
    }

    cout << "\n=== Rekap Hari Ini ===\n";
    cout << "Jumlah penyewaan : " << jumlah << "\n";
    cout << "Sepeda biasa     : " << banyak_biasa << "\n";
    cout << "Sepeda listrik   : " << banyak_listrik << "\n";
    cout << "Total pendapatan : " << total << "\n";
    cout << "Rata-rata biaya  : " << static_cast<double>(total) / jumlah << "\n";
    // TODO 5c: cetak "Tertinggi        : " diikuti nama dan biaya tertinggi dalam kurung.

    cout << "\nSebaran jenis:\n";
    // TODO 6: dua baris batang, satu untuk Biasa dan satu untuk Listrik, memakai perulangan bersarang:
    //         perulangan luar memilih label dan jumlahnya, perulangan dalam mencetak tanda # sebanyak itu.
    //         Format tiap baris: label rata kiri selebar 8, lalu "| ", batang, spasi, jumlah. Contoh: "Biasa   | ## 2"

    return 0;
}
