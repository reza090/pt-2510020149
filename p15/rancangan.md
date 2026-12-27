# Rancangan Top-Down: Kasir Kedai Kopi

## 1. Masalah dan Pengguna
Pengguna program ini adalah barista atau kasir di sebuah kedai kopi kecil. Pencatatan pesanan secara manual di kertas sering menyebabkan kesalahan hitung total harga, lupa mengurangi stok minuman, kesulitan mengetahui menu mana yang paling laku, serta data penjualan yang hilang saat pergantian shift atau ketika program ditutup. Program konsol **Kasir Kedai Kopi** ini membantu kasir melihat daftar menu beserta stoknya, melayani pembeli sekaligus mencetak struk, memantau rekap penjualan dan menu terlaris, menambah serta mencari menu, dan menyimpan seluruh data ke berkas teks (`menu.txt`) secara otomatis antar sesi.

## 2. Struktur Data (`struct`) dan Format Berkas
Satu catatan menu disimpan dalam `struct Menu` menggunakan larik berkapasitas `MAKS = 50`:

| Nama Ruang | Tipe Data | Keterangan |
|---|---|---|
| `harga` | `double` | Harga satuan menu dalam rupiah (tanpa spasi) |
| `stok` | `int` | Jumlah stok yang tersedia saat ini |
| `terjual` | `int` | Total jumlah porsi/gelas yang sudah terjual |
| `nama` | `string` | Nama menu kopi/minuman (boleh mengandung spasi) |

**Format satu baris berkas (`menu.txt`):**
`harga stok terjual nama`
*(Nama ditaruh paling akhir karena boleh mengandung spasi, sehingga mudah dibaca dengan `getline` setelah `ignore()`)*

Contoh isi berkas `menu.txt` (minimal 5 catatan untuk versi akhir):
```text
18000 20 5 Kopi Susu Gula Aren
15000 15 3 Americano Dingin
22000 10 2 Matcha Latte
20000 12 4 Cappuccino
16000 18 1 Espresso
```

## 3. Bagan Hierarki
```text
main
├── muatDaftar (P16 - berkas)
├── bacaBulat (pembantu validasi angka)
├── tampilkanMenu
├── layaniPembeli
│   ├── tampilkanMenu
│   └── bacaBulat
├── cetakRekap
├── tambahMenu
│   ├── bacaTeks
│   └── bacaBulat
├── cariMenu (P16 - fitur tambahan)
│   └── bacaTeks
└── simpanDaftar (P16 - berkas)
```

## 4. Tabel Fungsi
| Nama Fungsi | Parameter | Tugas |
|---|---|---|
| `bacaBulat` | `(string label, int bawah, int atas)` | Meminta bilangan bulat dalam rentang tertentu dan menolak input salah tipe tanpa *infinite loop* |
| `bacaTeks` | `(string label)` | Meminta input teks dan menolak string kosong atau hanya spasi |
| `tampilkanMenu` | `(const Menu daftar[], int jumlah)` | Menampilkan daftar menu, harga, stok tersedia, dan jumlah terjual |
| `layaniPembeli` | `(Menu daftar[], int jumlah)` | Memilih menu, memvalidasi stok cukup, mengurangi `stok`, menambah `terjual`, dan mencetak struk |
| `cetakRekap` | `(const Menu daftar[], int jumlah)` | Menghitung total pendapatan, total item terjual, dan menampilkan menu paling laris |
| `tambahMenu` | `(Menu daftar[], int& jumlah)` | Menambah menu baru ke dalam larik selama `jumlah < MAKS` |
| `cariMenu` | `(const Menu daftar[], int jumlah)` | Mencari menu berdasarkan kata kunci nama menu |
| `muatDaftar` | `(Menu daftar[], string nama_berkas)` | Membaca data menu dari `menu.txt` saat program dibuka; mengembalikan `0` bila berkas belum ada |
| `simpanDaftar` | `(const Menu daftar[], int jumlah, string nama_berkas)` | Menyimpan seluruh daftar menu ke `menu.txt` saat memilih menu `0` |

## 5. Rencana Tahap Pengerjaan
- **Tahap 1 (Pertemuan 15):** Menyalin `kerangka_awal.cpp`, mengganti `struct` menjadi `Menu`, membuat menu `do-while` + `switch` di `main`, `bacaBulat`, `bacaTeks`, dan seluruh stub fungsi sesuai bagan hierarki.
- **Tahap 2 (Pertemuan 15):** Merinci logika fitur inti satu per satu (`tampilkanMenu`, `layaniPembeli`, `cetakRekap`, `tambahMenu`). Commit pertama: `"Tugas besar: rancangan dan fitur inti"`.
- **Tahap 3 (Pertemuan 16 / di rumah):** Melengkapi `muatDaftar`, `simpanDaftar`, dan fitur tambahan `cariMenu`. Melakukan empat pengujian dan melengkapi `catatan.md`.

## 6. Empat Skenario Uji
1. **Kasus normal:** Tambah menu, tampilkan daftar menu, layani pembelian (cek struk, stok berkurang, terjual bertambah), lalu cek rekap penjualan dan menu terlaris.
2. **Salah tipe:** Masukkan huruf (`abc`) saat diminta pilihan menu, harga, stok, atau jumlah beli; masukkan teks kosong pada nama menu. Pastikan program menolak dan meminta ulang tanpa berputar terus.
3. **Kasus batas:** Coba beli melebihi stok yang tersedia (harus ditolak); coba lihat rekap saat belum ada penjualan; coba tambah menu saat larik penuh (`MAKS`).
4. **Berkas teks:** Jalankan saat `menu.txt` belum ada (harus mulai kosong, bukan error); tambah data lalu pilih `0` untuk menyimpan; buka kembali program dan pastikan data masih tersimpan.