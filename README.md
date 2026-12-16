<div align="center">

# Sistem Perpustakaan

**Mini project integrasi searching dan sorting berbasis C++ console**

![Bahasa](https://img.shields.io/badge/bahasa-C%2B%2B-00599C?style=flat-square)
![Standar](https://img.shields.io/badge/standar-C%2B%2B98-blue?style=flat-square)
![Library](https://img.shields.io/badge/library-iostream%20%7C%20string%20%7C%20ctime-informational?style=flat-square)
![Platform](https://img.shields.io/badge/platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey?style=flat-square)

</div>

---

## Ringkasan

Program manajemen perpustakaan sederhana yang berjalan di terminal. Seluruh struktur data dan algoritma ditulis manual tanpa container maupun fungsi bawaan STL, sehingga setiap proses (sorting, searching, antrian, tumpukan riwayat) dapat ditelusuri langkah demi langkah.

## Fitur

- Tambah buku dengan validasi kode unik dan rentang tahun terbit
- Tampilkan seluruh koleksi buku beserta status pinjam
- Pencarian buku berdasarkan kode dengan Binary Search
- Pencarian buku berdasarkan judul dengan Linear Search (tidak peka huruf besar atau kecil, menampilkan semua judul yang sama)
- Pengurutan berdasarkan kode, judul, atau tahun terbit dengan empat algoritma pilihan
- Peminjaman dan pengembalian buku per anggota (maksimal 5 buku per anggota)
- Antrian tunggu otomatis ketika buku sedang dipinjam
- Riwayat peminjaman terakhir dan pembatalan peminjaman (undo)
- Daftar buku terpopuler
- Analisis performa sorting dan searching pada tiga ukuran data

## Struktur Data dan Algoritma

| Komponen | Implementasi |
|---|---|
| Penyimpanan buku | Array dari struct `Buku` |
| Data anggota | Array dari struct `Anggota` |
| Antrian tunggu | Array dengan operasi masuk dan hapus (FIFO) |
| Riwayat peminjaman | Array dengan operasi push dan pop (LIFO) |
| Buku terpopuler | Selection Sort pada salinan data |

| Algoritma | Kegunaan | Kompleksitas waktu |
|---|---|---|
| Bubble Sort | Pengurutan | O(n^2) |
| Selection Sort | Pengurutan | O(n^2) |
| Merge Sort | Pengurutan | O(n log n) |
| Quick Sort (pivot tengah) | Pengurutan | O(n log n) rata-rata |
| Linear Search | Pencarian judul | O(n) |
| Binary Search | Pencarian kode | O(log n), data wajib terurut |

Prasyarat Binary Search ditangani otomatis. Jika data belum terurut berdasarkan kode, program mengurutkannya dengan Merge Sort sebelum pencarian dijalankan.

## Algoritma yang Digunakan

**Total: 6 algoritma, yaitu 2 algoritma searching dan 4 algoritma sorting.**

### Searching (2 algoritma)

| No | Algoritma | Digunakan pada |
|---:|---|---|
| 1 | Linear Search | Menu 4 (cari judul), serta pengecekan kode duplikat, peminjaman, pengembalian, dan penampilan antrian, riwayat, dan anggota |
| 2 | Binary Search | Menu 3 (cari kode) dan analisis performa (menu 13) |

### Sorting (4 algoritma)

| No | Algoritma | Digunakan pada |
|---:|---|---|
| 1 | Bubble Sort | Menu 5 (pilihan pengguna) dan analisis performa |
| 2 | Selection Sort | Menu 5 (pilihan pengguna), buku terpopuler (menu 11), dan analisis performa |
| 3 | Merge Sort | Menu 5 (pilihan pengguna), pengurutan otomatis sebelum Binary Search, dan analisis performa |
| 4 | Quick Sort (pivot tengah) | Menu 5 (pilihan pengguna) dan analisis performa |

### Ringkasan jumlah

| Kategori | Jumlah | Algoritma |
|---|---:|---|
| Searching | 2 | Linear Search, Binary Search |
| Sorting | 4 | Bubble Sort, Selection Sort, Merge Sort, Quick Sort |
| **Total** | **6** | |

## Cara Menjalankan

### Dev C++

1. Buka Dev C++, pilih File, New, Source File.
2. Salin isi `mini_project_perpustakaan.cpp` ke editor.
3. Tekan F11 untuk compile dan run.

### Terminal (g++)

```bash
g++ mini_project_perpustakaan.cpp -o perpustakaan
./perpustakaan
```

Di Windows, jalankan `perpustakaan.exe`.

## Menu Program

```
1.  Tambah Buku
2.  Tampilkan Semua Buku
3.  Cari Buku berdasarkan Kode (Binary Search)
4.  Cari Buku berdasarkan Judul (Linear Search)
5.  Urutkan Buku
6.  Pinjam Buku
7.  Kembalikan Buku
8.  Tampilkan Antrian Tunggu (Queue)
9.  Tampilkan Riwayat Peminjaman (Stack)
10. Batalkan Peminjaman Terakhir (Undo)
11. Tampilkan Buku Terpopuler
12. Tampilkan Daftar Anggota
13. Analisis Performa Sorting dan Searching
0.  Keluar
```

Program memuat 8 buku dan 4 anggota contoh saat dijalankan. Kode buku tidak peka huruf besar atau kecil (`b001` dibaca sebagai `B001`).

## Alur Program

```mermaid
flowchart TD
    A([Mulai]) --> B[Muat data contoh]
    B --> C[Tampilkan menu]
    C --> D{Pilihan menu}
    D -->|1| E[Tambah buku]
    D -->|2| F[Tampilkan buku]
    D -->|3| G{Data terurut berdasarkan kode?}
    G -->|Tidak| H[Merge Sort berdasarkan kode]
    G -->|Ya| I[Binary Search]
    H --> I
    D -->|4| J[Linear Search judul]
    D -->|5| K[Pilih kriteria dan algoritma, lalu urutkan]
    D -->|6| L{Buku tersedia?}
    L -->|Ya| M[Catat peminjaman dan riwayat]
    L -->|Tidak| N[Masuk antrian tunggu]
    D -->|7| O[Kembalikan buku]
    O --> P{Ada antrian untuk buku ini?}
    P -->|Ya| Q[Pinjamkan otomatis ke antrian pertama]
    P -->|Tidak| C
    D -->|8 sampai 13| R[Antrian, riwayat, undo, populer, anggota, performa]
    D -->|0| S([Selesai])
    E --> C
    F --> C
    I --> C
    J --> C
    K --> C
    M --> C
    N --> C
    Q --> C
    R --> C
```

## Analisis Performa

Menu 13 mengukur waktu dan jumlah perbandingan pada data acak berukuran 100, 1000, dan 5000. Contoh hasil (kompilasi tanpa optimasi, hasil akan berbeda pada setiap perangkat):

**Sorting berdasarkan kode buku**

| n | Algoritma | Waktu (ms) | Perbandingan |
|---:|---|---:|---:|
| 1000 | Bubble Sort | 21.812 | 498.720 |
| 1000 | Selection Sort | 3.405 | 499.500 |
| 1000 | Merge Sort | 0.602 | 8.720 |
| 1000 | Quick Sort | 0.630 | 10.228 |
| 5000 | Bubble Sort | 558.769 | 12.491.284 |
| 5000 | Selection Sort | 83.266 | 12.497.500 |
| 5000 | Merge Sort | 3.616 | 55.295 |
| 5000 | Quick Sort | 3.540 | 72.414 |

**Searching pada data terurut (Worst Case, kode tidak ditemukan)**

| n | Algoritma | Langkah | Waktu per pencarian (mikrodetik) |
|---:|---|---:|---:|
| 1000 | Linear Search | 1000 | 10.608 |
| 1000 | Binary Search | 10 | 0.164 |
| 5000 | Linear Search | 5000 | 52.993 |
| 5000 | Binary Search | 13 | 0.211 |

Algoritma O(n log n) jauh lebih efisien daripada O(n^2) saat data membesar, dan Binary Search tetap hanya butuh belasan langkah ketika Linear Search harus memeriksa seluruh data.

## Penanganan Kasus Tepi

- Data kosong pada tampilan, pencarian, dan pengurutan
- Kode buku duplikat ditolak saat penambahan
- Kode atau judul tidak ditemukan
- Input bukan angka atau di luar rentang diminta ulang
- Anggota meminjam buku yang sama dua kali atau masuk antrian dua kali
- Batas 5 buku per anggota dan batas kapasitas array

## Batasan

| Data | Kapasitas maksimal |
|---|---:|
| Buku | 200 |
| Anggota | 50 |
| Buku per anggota | 5 |
| Antrian tunggu | 100 |
| Riwayat peminjaman | 100 |
| Data uji performa | 5000 |

Data bersifat sementara di memori dan tidak disimpan ke file.

## Struktur Repositori

```
.
├── mini_project_perpustakaan.cpp
└── README.md
```