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
        bool sah = false;
        do {
            cout << "Nama: ";
            getline(cin, nama);

            int panjang = nama.length();
            bool ada_huruf = false;
            bool ada_angka = false;
            for (int i = 0; i < panjang; i++) {
                    if (nama[i] != ' ') {
                    ada_huruf = true;
                    }
                    if (isdigit(nama[i])) {
                        ada_angka = true;
                    }
                }

            if (!ada_huruf) {
                cout << "Nama tidak boleh kosong.\n";
                } else if (ada_angka) {
                    cout << "Nama tidak boleh mengandung angka.\n";
                } else {
                sah = true;
                for (int i = 0; i < panjang; i++) {
                    nama[i] = toupper(nama[i]);
                }
                }
            } while (!sah);

        // TODO 2: baca jenis (char), jadikan huruf besar, ulangi selama bukan 'B' atau 'L'.
        //         Pesan penolakan: "Hanya B (biasa) atau L (listrik). Jenis (B/L): "
        cout << "Jenis (B/L): ";
        cin >> jenis;
        jenis = toupper(jenis);
        while (jenis != 'B' && jenis != 'L') {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Hanya B (biasa) atau L (listrik). Jenis (B/L): ";
            cin >> jenis;
            jenis = toupper(jenis);
        }
        cin.ignore(1000, '\n');

        // TODO 3: baca durasi dengan aman (bilangan bulat 1 sampai 12), pola seperti jumlah di atas.
        //         Pesan penolakan: "Harus bilangan bulat 1 sampai 12. Durasi (jam): "
        cout << "Durasi (jam, 1-12): ";
        cin >> durasi;
        while (cin.fail() || durasi < 1 || durasi > 12) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Harus bilangan bulat 1 sampai 12. Durasi (jam): ";
            cin >> durasi;
        }
        cin.ignore(1000, '\n');

        // TODO 4: hitung biaya dan tentukan nama_jenis ("Biasa" atau "Listrik"):
        //         biaya = tarif awal + (durasi - 1) * tarif lanjut, lalu dibatasi tarif maksimum jenisnya.
        //         Tambah banyak_biasa atau banyak_listrik.
        int biaya = 0;
        string nama_jenis;
        if (jenis == 'B') {
            biaya = TARIF_AWAL_BIASA + (durasi - 1) * TARIF_LANJUT_BIASA;
            if (biaya > MAKS_BIASA) {
                biaya = MAKS_BIASA;
            }
            nama_jenis = "Biasa";
            banyak_biasa++;
        } else if (jenis == 'L') {
            biaya = TARIF_AWAL_LISTRIK + (durasi - 1) * TARIF_LANJUT_LISTRIK;
            if (biaya > MAKS_LISTRIK) {
                biaya = MAKS_LISTRIK;
            }
            nama_jenis = "Listrik";
            banyak_listrik++;
        }
        

        cout << "  " << left << setw(16) << nama << setw(8) << nama_jenis
             << right << setw(4) << durasi << " jam" << setw(9) << biaya << "\n";

        total += biaya;
        if (biaya > biaya_tertinggi) {
            biaya_tertinggi = biaya;
            nama_tertinggi = nama;
        }
        // TODO 5b: perbarui biaya tertinggi dan nama penyewanya bila biaya ini lebih tinggi.
    }

    cout << "\n=== Rekap Hari Ini ===\n";
    cout << "Jumlah penyewaan : " << jumlah << "\n";
    cout << "Sepeda biasa     : " << banyak_biasa << "\n";
    cout << "Sepeda listrik   : " << banyak_listrik << "\n";
    cout << "Total pendapatan : " << total << "\n";
    cout << "Rata-rata biaya  : " << static_cast<double>(total) / jumlah << "\n";
    cout << "Tertinggi        : " << nama_tertinggi << " (" << biaya_tertinggi << ")\n";
    // TODO 5c: cetak "Tertinggi        : " diikuti nama dan biaya tertinggi dalam kurung.

    cout << "\nSebaran jenis:\n";
    for (int baris=0; baris<2; baris++){
        int banyak =0;
        string label;
        if (baris==0){
            banyak = banyak_biasa;
            label = "Biasa";
        } else {
            banyak = banyak_listrik;
            label = "Listrik";     
        }
        cout << left << setw(8) << label << "| ";
        for (int i=0; i<banyak; i++){
            cout << "#";
        }
        cout << " " << banyak << "\n";
    }   
    
    

    // TODO 6: dua baris batang, satu untuk Biasa dan satu untuk Listrik, memakai perulangan bersarang:
    //         perulangan luar memilih label dan jumlahnya, perulangan dalam mencetak tanda # sebanyak itu.
    //         Format tiap baris: label rata kiri selebar 8, lalu "| ", batang, spasi, jumlah. Contoh: "Biasa   | ## 2"

    return 0;
}
