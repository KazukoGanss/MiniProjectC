<div align="center">

# <img src="https://api.iconify.design/lucide/library.svg?color=%230969da" width="34" height="34" align="top" alt=""> Sistem Perpustakaan

**Mini project integrasi Searching dan Sorting berbasis C++ console**

Seluruh struktur data dan algoritma ditulis manual, sehingga setiap langkahnya dapat ditelusuri.

![Kelompok](https://img.shields.io/badge/kelompok-3-0969da?style=for-the-badge)
![Bahasa](https://img.shields.io/badge/bahasa-C%2B%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![Standar](https://img.shields.io/badge/standar-C%2B%2B98-blue?style=for-the-badge)
![Algoritma](https://img.shields.io/badge/algoritma-6-success?style=for-the-badge)
![Platform](https://img.shields.io/badge/platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey?style=for-the-badge)

[Anggota](#anggota-kelompok) •
[Fitur](#fitur) •
[Algoritma](#algoritma-yang-digunakan) •
[Cara Menjalankan](#cara-menjalankan) •
[Pseudocode](#pseudocode) •
[Analisis Performa](#analisis-performa)

</div>

---

<a id="daftar-isi"></a>
## <img src="https://api.iconify.design/lucide/list-ordered.svg?color=%230969da" width="20" height="20" align="top" alt=""> Daftar Isi

- [Ringkasan](#ringkasan)
- [Anggota Kelompok 3](#anggota-kelompok)
- [Fitur](#fitur)
- [Struktur Data](#struktur-data)
- [Algoritma yang Digunakan](#algoritma-yang-digunakan)
- [Cara Menjalankan](#cara-menjalankan)
- [Menu Program](#menu-program)
- [Alur Program](#alur-program)
- [Pseudocode](#pseudocode)
- [Analisis Performa](#analisis-performa)
- [Penanganan Kasus Tepi](#penanganan-kasus-tepi)
- [Batasan](#batasan)
- [Struktur Repositori](#struktur-repositori)

---

<a id="ringkasan"></a>
## <img src="https://api.iconify.design/lucide/info.svg?color=%230969da" width="20" height="20" align="top" alt=""> Ringkasan

Program manajemen perpustakaan sederhana yang berjalan di terminal. Seluruh struktur data dan algoritma ditulis manual tanpa container maupun fungsi bawaan STL, sehingga setiap proses (sorting, searching, antrian, tumpukan riwayat) dapat ditelusuri langkah demi langkah.

> [!NOTE]
> Program memuat **8 buku** dan **4 anggota** contoh saat dijalankan. Kode buku tidak peka huruf besar atau kecil (`b001` dibaca sebagai `B001`).

<a id="anggota-kelompok"></a>
## <img src="https://api.iconify.design/lucide/users.svg?color=%230969da" width="20" height="20" align="top" alt=""> Anggota Kelompok 3

<table align="center" width="100%">
  <tr>
    <td align="center" width="50%">
      <br>
      <img src="https://api.iconify.design/lucide/circle-user-round.svg?color=%230969da" width="56" height="56" alt="">
      <br><br>
      <b>Attaufiq Bayu Qurrahman</b>
      <br><br>
      <img src="https://img.shields.io/badge/NIM-13020260164-0969da?style=flat-square" alt="NIM 13020260164">
      <br><br>
    </td>
    <td align="center" width="50%">
      <br>
      <img src="https://api.iconify.design/lucide/circle-user-round.svg?color=%230969da" width="56" height="56" alt="">
      <br><br>
      <b>Muhammad Subair</b>
      <br><br>
      <img src="https://img.shields.io/badge/NIM-13020260165-0969da?style=flat-square" alt="NIM 13020260165">
      <br><br>
    </td>
  </tr>
</table>

<a id="fitur"></a>
## <img src="https://api.iconify.design/lucide/sparkles.svg?color=%230969da" width="20" height="20" align="top" alt=""> Fitur

| | Fitur | Keterangan |
|:-:|---|---|
| <img src="https://api.iconify.design/lucide/circle-plus.svg?color=%230969da" width="18" height="18" align="top" alt=""> | Tambah buku | Validasi kode unik dan rentang tahun terbit |
| <img src="https://api.iconify.design/lucide/book-open.svg?color=%230969da" width="18" height="18" align="top" alt=""> | Tampilkan koleksi | Seluruh buku beserta status pinjam |
| <img src="https://api.iconify.design/lucide/search.svg?color=%230969da" width="18" height="18" align="top" alt=""> | Cari berdasarkan kode | **Binary Search** |
| <img src="https://api.iconify.design/lucide/text-search.svg?color=%230969da" width="18" height="18" align="top" alt=""> | Cari berdasarkan judul | **Linear Search**, tidak peka huruf besar atau kecil, menampilkan semua judul yang sama |
| <img src="https://api.iconify.design/lucide/arrow-up-down.svg?color=%230969da" width="18" height="18" align="top" alt=""> | Urutkan buku | Kriteria kode, judul, atau tahun terbit dengan empat algoritma pilihan |
| <img src="https://api.iconify.design/lucide/arrow-left-right.svg?color=%230969da" width="18" height="18" align="top" alt=""> | Pinjam dan kembalikan | Per anggota, maksimal 5 buku |
| <img src="https://api.iconify.design/lucide/clock.svg?color=%230969da" width="18" height="18" align="top" alt=""> | Antrian tunggu | Otomatis ketika buku sedang dipinjam |
| <img src="https://api.iconify.design/lucide/undo-2.svg?color=%230969da" width="18" height="18" align="top" alt=""> | Riwayat dan undo | Riwayat peminjaman terakhir dan pembatalan |
| <img src="https://api.iconify.design/lucide/trophy.svg?color=%230969da" width="18" height="18" align="top" alt=""> | Buku terpopuler | Berdasarkan jumlah peminjaman |
| <img src="https://api.iconify.design/lucide/trending-up.svg?color=%230969da" width="18" height="18" align="top" alt=""> | Analisis performa | Sorting dan searching pada tiga ukuran data |

<a id="struktur-data"></a>
## <img src="https://api.iconify.design/lucide/database.svg?color=%230969da" width="20" height="20" align="top" alt=""> Struktur Data

| Komponen | Implementasi |
|---|---|
| Penyimpanan buku | Array dari struct `Buku` |
| Data anggota | Array dari struct `Anggota` |
| Antrian tunggu | Array dengan operasi masuk dan hapus |
| Riwayat peminjaman | Array dengan operasi push dan pop |
| Buku terpopuler | Selection Sort pada salinan data |

```mermaid
classDiagram
    class Buku {
        +string kode
        +string judul
        +string penulis
        +int tahun
        +bool dipinjam
        +int jumlahPinjam
    }
    class Anggota {
        +int id
        +string nama
        +int jumlahPinjam
        +string daftarKode[5]
    }
    class Transaksi {
        +int idAnggota
        +string kode
    }
    Anggota "1" --> "0..5" Buku : meminjam
    Transaksi ..> Anggota : idAnggota
    Transaksi ..> Buku : kode
```

> `Transaksi` dipakai untuk dua struktur sekaligus: **antrian tunggu** dan **riwayat peminjaman**.

<a id="algoritma-yang-digunakan"></a>
## <img src="https://api.iconify.design/lucide/cpu.svg?color=%230969da" width="20" height="20" align="top" alt=""> Algoritma yang Digunakan

**Total: 6 algoritma, yaitu 2 algoritma searching dan 4 algoritma sorting.**

### Kompleksitas

| Algoritma | Kategori | Terbaik | Rata-rata | Terburuk | Memori tambahan | Stabil |
|---|---|:-:|:-:|:-:|:-:|:-:|
| Bubble Sort | Sorting | O(n) ¹ | O(n²) | O(n²) | O(1) | Ya |
| Selection Sort | Sorting | O(n²) | O(n²) | O(n²) | O(1) | Tidak |
| Merge Sort | Sorting | O(n log n) | O(n log n) | O(n log n) | O(n) | Ya |
| Quick Sort (pivot tengah) | Sorting | O(n log n) | O(n log n) | O(n²) | O(log n) | Tidak |
| Linear Search | Searching | O(1) | O(n) | O(n) | O(1) | - |
| Binary Search | Searching | O(1) | O(log n) | O(log n) | O(1) | - |

¹ Bubble Sort pada program ini berhenti lebih awal jika satu putaran tidak ada pertukaran.

### Lokasi penggunaan

#### Searching (2 algoritma)

| No | Algoritma | Digunakan pada |
|---:|---|---|
| 1 | Linear Search | Menu 4 (cari judul), serta pengecekan kode duplikat, peminjaman, pengembalian, dan penampilan antrian, riwayat, dan anggota |
| 2 | Binary Search | Menu 3 (cari kode) dan analisis performa (menu 13) |

#### Sorting (4 algoritma)

| No | Algoritma | Digunakan pada |
|---:|---|---|
| 1 | Bubble Sort | Menu 5 (pilihan pengguna) dan analisis performa |
| 2 | Selection Sort | Menu 5 (pilihan pengguna), buku terpopuler (menu 11), dan analisis performa |
| 3 | Merge Sort | Menu 5 (pilihan pengguna), pengurutan otomatis sebelum Binary Search, dan analisis performa |
| 4 | Quick Sort (pivot tengah) | Menu 5 (pilihan pengguna) dan analisis performa |

> [!IMPORTANT]
> Prasyarat Binary Search ditangani otomatis. Jika data belum terurut berdasarkan kode, program mengurutkannya dengan **Merge Sort** sebelum pencarian dijalankan.

<a id="cara-menjalankan"></a>
## <img src="https://api.iconify.design/lucide/play.svg?color=%230969da" width="20" height="20" align="top" alt=""> Cara Menjalankan

<details open>
<summary><b>Terminal (g++)</b></summary>

```bash
g++ mini_project_perpustakaan.cpp -o perpustakaan
./perpustakaan
```

Di Windows, jalankan `perpustakaan.exe`.

</details>

<details>
<summary><b>Dev C++</b></summary>

1. Buka Dev C++, pilih **File → New → Source File**.
2. Salin isi `mini_project_perpustakaan.cpp` ke editor.
3. Tekan **F11** untuk compile dan run.

</details>

<a id="menu-program"></a>
## <img src="https://api.iconify.design/lucide/list.svg?color=%230969da" width="20" height="20" align="top" alt=""> Menu Program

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

<a id="alur-program"></a>
## <img src="https://api.iconify.design/lucide/git-branch.svg?color=%230969da" width="20" height="20" align="top" alt=""> Alur Program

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

<a id="pseudocode"></a>
## <img src="https://api.iconify.design/lucide/file-code.svg?color=%230969da" width="20" height="20" align="top" alt=""> Pseudocode

Pseudocode berikut mengikuti logika pada `mini_project_perpustakaan.cpp`. Klik setiap bagian untuk membuka. Kata kunci pseudocode (huruf kapital) memakai bahasa Inggris, sedangkan nama variabel dan fungsi tetap mengikuti kode program.

**Konvensi penulisan**

| Simbol | Arti |
|---|---|
| `←` | Penugasan nilai |
| `a[0..n-1]` | Array berindeks mulai dari 0 |
| `tukar(x, y)` | Menukar isi `x` dan `y` |
| `div` | Pembagian bilangan bulat |

### 1. Fungsi pembanding (dasar semua sorting)

Seluruh algoritma sorting memakai satu fungsi pembanding yang sama, sehingga kriteria dapat diganti tanpa mengubah algoritmanya. Fungsi ini juga menghitung jumlah perbandingan untuk analisis performa.

<details>
<summary><b>lebihKecil(a, b, kriteria)</b></summary>

```text
FUNCTION lebihKecil(a, b, kriteria) → boolean
    jumlahBanding ← jumlahBanding + 1

    IF kriteria = JUDUL THEN
        IF hurufKecil(a.judul) ≠ hurufKecil(b.judul) THEN
            RETURN hurufKecil(a.judul) < hurufKecil(b.judul)
    ELSE IF kriteria = TAHUN THEN
        IF a.tahun ≠ b.tahun THEN
            RETURN a.tahun < b.tahun
    ELSE IF kriteria = POPULER THEN
        IF a.jumlahPinjam ≠ b.jumlahPinjam THEN
            RETURN a.jumlahPinjam > b.jumlahPinjam

    RETURN a.kode < b.kode
END FUNCTION
```

</details>

### 2. Algoritma sorting

<details>
<summary><b>Bubble Sort</b> (dengan penghentian dini)</summary>

```text
PROCEDURE bubbleSort(a, n, kriteria)
    FOR i ← 0 TO n - 2
        adaTukar ← salah
        FOR j ← 0 TO n - 2 - i
            IF lebihKecil(a[j + 1], a[j], kriteria) THEN
                tukar(a[j], a[j + 1])
                adaTukar ← benar
            END IF
        END FOR
        IF adaTukar = salah THEN
            BREAK
        END IF
    END FOR
END PROCEDURE
```

</details>

<details>
<summary><b>Selection Sort</b></summary>

```text
PROCEDURE selectionSort(a, n, kriteria)
    FOR i ← 0 TO n - 2
        indeksMin ← i
        FOR j ← i + 1 TO n - 1
            IF lebihKecil(a[j], a[indeksMin], kriteria) THEN
                indeksMin ← j
            END IF
        END FOR
        IF indeksMin ≠ i THEN
            tukar(a[i], a[indeksMin])
        END IF
    END FOR
END PROCEDURE
```

</details>

<details>
<summary><b>Merge Sort</b></summary>

```text
PROCEDURE mergeSort(a, kiri, kanan, kriteria)
    IF kiri < kanan THEN
        tengah ← kiri + (kanan - kiri) div 2
        mergeSort(a, kiri, tengah, kriteria)
        mergeSort(a, tengah + 1, kanan, kriteria)
        gabung(a, kiri, tengah, kanan, kriteria)
    END IF
END PROCEDURE

PROCEDURE gabung(a, kiri, tengah, kanan, kriteria)
    i ← kiri
    j ← tengah + 1
    k ← kiri

    WHILE i ≤ tengah AND j ≤ kanan
        IF lebihKecil(a[j], a[i], kriteria) THEN
            bantu[k] ← a[j]
            j ← j + 1
        ELSE
            bantu[k] ← a[i]
            i ← i + 1
        END IF
        k ← k + 1
    END WHILE

    WHILE i ≤ tengah
        bantu[k] ← a[i];  i ← i + 1;  k ← k + 1
    WHILE j ≤ kanan
        bantu[k] ← a[j];  j ← j + 1;  k ← k + 1

    FOR k ← kiri TO kanan
        a[k] ← bantu[k]
END PROCEDURE
```

</details>

<details>
<summary><b>Quick Sort</b> (pivot tengah)</summary>

```text
PROCEDURE quickSort(a, kiri, kanan, kriteria)
    IF kiri < kanan THEN
        p ← partisi(a, kiri, kanan, kriteria)
        quickSort(a, kiri, p - 1, kriteria)
        quickSort(a, p + 1, kanan, kriteria)
    END IF
END PROCEDURE

FUNCTION partisi(a, kiri, kanan, kriteria) → integer
    tengah ← kiri + (kanan - kiri) div 2
    tukar(a[tengah], a[kanan])
    pivot ← a[kanan]
    i ← kiri - 1

    FOR j ← kiri TO kanan - 1
        IF lebihKecil(a[j], pivot, kriteria) THEN
            i ← i + 1
            tukar(a[i], a[j])
        END IF
    END FOR

    tukar(a[i + 1], a[kanan])
    RETURN i + 1
END FUNCTION
```

</details>

### 3. Algoritma searching

<details>
<summary><b>Linear Search berdasarkan kode</b> (dipakai di banyak proses internal)</summary>

```text
FUNCTION cariLinearKode(a, n, kode, langkah) → integer
    FOR i ← 0 TO n - 1
        langkah ← langkah + 1
        IF a[i].kode = kode THEN
            RETURN i
        END IF
    END FOR
    RETURN -1
END FUNCTION
```

</details>

<details>
<summary><b>Linear Search berdasarkan judul</b> (Menu 4)</summary>

```text
FUNCTION cariLinearJudul(a, n, judul, hasil, langkah) → integer
    target ← hurufKecil(judul)
    jumlah ← 0

    FOR i ← 0 TO n - 1
        langkah ← langkah + 1
        IF hurufKecil(a[i].judul) = target THEN
            hasil[jumlah] ← i
            jumlah ← jumlah + 1
        END IF
    END FOR

    RETURN jumlah
END FUNCTION
```

</details>

<details>
<summary><b>Binary Search berdasarkan kode</b> (Menu 3)</summary>

```text
FUNCTION cariBinaryKode(a, n, kode, langkah) → integer
    low ← 0
    high ← n - 1

    WHILE low ≤ high
        mid ← low + (high - low) div 2
        langkah ← langkah + 1

        IF a[mid].kode = kode THEN
            RETURN mid
        ELSE IF a[mid].kode < kode THEN
            low ← mid + 1
        ELSE
            high ← mid - 1
        END IF
    END WHILE

    RETURN -1
END FUNCTION
```

</details>

<details>
<summary><b>Alur Menu 3: prasyarat Binary Search ditangani otomatis</b></summary>

```text
PROCEDURE menuCariKode()
    IF jumlahBuku = 0 THEN
        DISPLAY "Data buku masih kosong"
        RETURN
    END IF

    kode ← bacaKode()

    IF terurutKode(buku, jumlahBuku) = salah THEN
        DISPLAY "Data diurutkan otomatis dengan Merge Sort"
        mergeSort(buku, 0, jumlahBuku - 1, KODE)
    END IF

    langkah ← 0
    indeks ← cariBinaryKode(buku, jumlahBuku, kode, langkah)

    IF indeks ≠ -1 THEN
        DISPLAY buku[indeks] dan jumlah langkah
    ELSE
        DISPLAY "tidak ditemukan" dan jumlah langkah
    END IF
END PROCEDURE
```

</details>

### 4. Antrian (Queue) dan Riwayat (Stack)

<details>
<summary><b>Operasi antrian tunggu</b></summary>

```text
FUNCTION masukAntrian(idAnggota, kode) → boolean
    IF jumlahAntrian ≥ MAKS_ANTRIAN THEN
        RETURN salah
    antrian[jumlahAntrian] ← (idAnggota, kode)
    jumlahAntrian ← jumlahAntrian + 1
    RETURN benar
END FUNCTION

PROCEDURE hapusAntrian(posisi)
    FOR i ← posisi TO jumlahAntrian - 2
        antrian[i] ← antrian[i + 1]
    jumlahAntrian ← jumlahAntrian - 1
END PROCEDURE
```

</details>

<details>
<summary><b>Operasi riwayat peminjaman</b></summary>

```text
PROCEDURE pushRiwayat(idAnggota, kode)
    IF jumlahRiwayat ≥ MAKS_RIWAYAT THEN
        FOR i ← 0 TO jumlahRiwayat - 2
            riwayat[i] ← riwayat[i + 1]
        jumlahRiwayat ← jumlahRiwayat - 1
    END IF
    riwayat[jumlahRiwayat] ← (idAnggota, kode)
    jumlahRiwayat ← jumlahRiwayat + 1
END PROCEDURE

PROCEDURE batalkanPinjamTerakhir()
    IF jumlahRiwayat = 0 THEN
        DISPLAY "Tidak ada peminjaman yang dapat dibatalkan"
        RETURN
    END IF

    terakhir ← riwayat[jumlahRiwayat - 1]
    jumlahRiwayat ← jumlahRiwayat - 1

    ia ← cariAnggota(terakhir.idAnggota)
    IF ia ≠ -1 AND anggotaMemegang(ia, terakhir.kode) THEN
        prosesKembali(terakhir.idAnggota, terakhir.kode)
    ELSE
        DISPLAY "Sudah dikembalikan sebelumnya, riwayat dihapus"
    END IF
END PROCEDURE
```

</details>

### 5. Peminjaman dan pengembalian

<details>
<summary><b>prosesPinjam</b></summary>

```text
FUNCTION prosesPinjam(idAnggota, kode) → boolean
    ia ← cariAnggota(idAnggota)
    IF ia = -1 THEN
        DISPLAY "Anggota tidak ditemukan";  RETURN salah

    ib ← cariLinearKode(buku, jumlahBuku, kode)
    IF ib = -1 THEN
        DISPLAY "Buku tidak ditemukan";  RETURN salah

    IF anggotaMemegang(ia, kode) THEN
        DISPLAY "Sudah meminjam buku ini";  RETURN salah

    IF buku[ib].dipinjam = salah THEN
        IF anggota[ia].jumlahPinjam ≥ 5 THEN
            DISPLAY "Batas peminjaman tercapai";  RETURN salah
        pinjamLangsung(ia, ib)
        RETURN benar
    END IF

    IF posisiAntrian(idAnggota, kode) ≠ -1 THEN
        DISPLAY "Sudah berada dalam antrian";  RETURN salah
    IF masukAntrian(idAnggota, kode) = salah THEN
        DISPLAY "Antrian penuh";  RETURN salah

    DISPLAY "Masuk antrian tunggu"
    RETURN salah
END FUNCTION

PROCEDURE pinjamLangsung(ia, ib)
    buku[ib].dipinjam ← benar
    buku[ib].jumlahPinjam ← buku[ib].jumlahPinjam + 1
    tambahkan buku[ib].kode ke anggota[ia].daftarKode
    pushRiwayat(anggota[ia].id, buku[ib].kode)
END PROCEDURE
```

</details>

<details>
<summary><b>prosesKembali dan prosesAntrian</b></summary>

```text
FUNCTION prosesKembali(idAnggota, kode) → boolean
    ia ← cariAnggota(idAnggota)
    IF ia = -1 THEN RETURN salah
    ib ← cariLinearKode(buku, jumlahBuku, kode)
    IF ib = -1 THEN RETURN salah
    IF anggotaMemegang(ia, kode) = salah THEN
        DISPLAY "Anggota tidak sedang meminjam buku ini"
        RETURN salah

    buku[ib].dipinjam ← salah
    hapusPinjamAnggota(ia, kode)
    DISPLAY "Buku berhasil dikembalikan"

    prosesAntrian(kode)
    RETURN benar
END FUNCTION

PROCEDURE prosesAntrian(kode)
    ib ← cariLinearKode(buku, jumlahBuku, kode)
    IF ib = -1 OR buku[ib].dipinjam THEN
        RETURN

    FOR i ← 0 TO jumlahAntrian - 1
        IF antrian[i].kode = kode THEN
            ia ← cariAnggota(antrian[i].idAnggota)
            IF ia ≠ -1
               AND anggota[ia].jumlahPinjam < 5
               AND anggotaMemegang(ia, kode) = salah THEN
                hapusAntrian(i)
                pinjamLangsung(ia, ib)
                DISPLAY "Antrian diproses: buku otomatis dipinjam"
                RETURN
            END IF
        END IF
    END FOR
END PROCEDURE
```

</details>

### 6. Buku terpopuler (Menu 11)

<details>
<summary><b>tampilPopuler</b></summary>

```text
PROCEDURE tampilPopuler()
    n ← 0
    FOR i ← 0 TO jumlahBuku - 1
        IF buku[i].jumlahPinjam > 0 THEN
            temp[n] ← buku[i]
            n ← n + 1
    END FOR

    IF n = 0 THEN
        DISPLAY "Belum ada buku yang pernah dipinjam"
        RETURN

    selectionSort(temp, n, POPULER)

    FOR i ← 0 TO min(n, 5) - 1
        DISPLAY temp[i]
END PROCEDURE
```

</details>

### 7. Analisis performa (Menu 13)

<details>
<summary><b>ukurSorting dan ukurSearching</b></summary>

```text
PROCEDURE ukurSorting(n)
    ulangan ← 100 IF n ≤ 100, 5 IF n ≤ 1000, ELSE 1
    isiDataUji(n)

    waktuSalin ← waktu menyalin data sebanyak ulangan kali
    FOR algoritma ∈ {Bubble, Selection, Merge, Quick}
        jumlahBanding ← 0
        mulai ← clock()
        REPEAT ulangan TIMES
            salinan ← salin(dataUji)
            urutkan(salinan, n, algoritma, KODE)
        selesai ← clock()

        waktu ← ((selesai - mulai) - waktuSalin) / ulangan
        banding ← jumlahBanding / ulangan
        DISPLAY n, algoritma, waktu, banding, status terurut
    END FOR
END PROCEDURE

PROCEDURE ukurSearching(n)
    isiDataUji(n)
    salinan ← salin(dataUji)
    mergeSort(salinan, 0, n - 1, KODE)

    target ← "ZZZZZ"
    hitung langkah Linear Search dan Binary Search
    ukur waktu rata-rata per pencarian dengan pengulangan banyak kali
    DISPLAY langkah dan waktu (mikrodetik) kedua algoritma
END PROCEDURE
```

</details>

<a id="analisis-performa"></a>
## <img src="https://api.iconify.design/lucide/gauge.svg?color=%230969da" width="20" height="20" align="top" alt=""> Analisis Performa

Menu 13 mengukur waktu dan jumlah perbandingan pada data acak berukuran **100, 1000, dan 5000**.

> [!NOTE]
> Contoh hasil di bawah diperoleh dari kompilasi tanpa optimasi. Angka akan berbeda pada setiap perangkat.

### Sorting berdasarkan kode buku

| n | Algoritma | Waktu (ms) | Perbandingan |
|---:|---|---:|---:|
| 1000 | Bubble Sort | 21.812 | 498720 |
| 1000 | Selection Sort | 3.405 | 499500 |
| 1000 | Merge Sort | 0.602 | 8720 |
| 1000 | Quick Sort | 0.630 | 10228 |
| 5000 | Bubble Sort | 558.769 | 12491284 |
| 5000 | Selection Sort | 83.266 | 12497500 |
| 5000 | Merge Sort | 3.616 | 55295 |
| 5000 | Quick Sort | 3.540 | 72414 |

### Searching pada data terurut (kasus terburuk, kode tidak ditemukan)

| n | Algoritma | Langkah | Waktu per pencarian (µs) |
|---:|---|---:|---:|
| 1000 | Linear Search | 1000 | 10.608 |
| 1000 | Binary Search | 10 | 0.164 |
| 5000 | Linear Search | 5000 | 52.993 |
| 5000 | Binary Search | 13 | 0.211 |

### Kesimpulan

- Algoritma **O(n log n)** (Merge dan Quick Sort) jauh lebih efisien daripada **O(n²)** (Bubble dan Selection Sort) saat data membesar. Pada n = 5000, Merge Sort sekitar 150 kali lebih cepat daripada Bubble Sort.
- **Binary Search** hanya butuh belasan langkah, sedangkan Linear Search harus memeriksa seluruh data.
- Selection Sort melakukan jumlah perbandingan hampir sama dengan Bubble Sort, tetapi lebih cepat karena jumlah pertukarannya jauh lebih sedikit.

<a id="penanganan-kasus-tepi"></a>
## <img src="https://api.iconify.design/lucide/shield-check.svg?color=%230969da" width="20" height="20" align="top" alt=""> Penanganan Kasus Tepi

- [x] Data kosong pada tampilan, pencarian, dan pengurutan
- [x] Kode buku duplikat ditolak saat penambahan
- [x] Kode atau judul tidak ditemukan
- [x] Input bukan angka atau di luar rentang diminta ulang
- [x] Anggota meminjam buku yang sama dua kali atau masuk antrian dua kali
- [x] Batas 5 buku per anggota dan batas kapasitas array

<a id="batasan"></a>
## <img src="https://api.iconify.design/lucide/ruler.svg?color=%230969da" width="20" height="20" align="top" alt=""> Batasan

| Data | Kapasitas maksimal |
|---|---:|
| Buku | 200 |
| Anggota | 50 |
| Buku per anggota | 5 |
| Antrian tunggu | 100 |
| Riwayat peminjaman | 100 |
| Data uji performa | 5000 |

> [!WARNING]
> Data bersifat sementara di memori dan **tidak disimpan ke file**. Seluruh perubahan hilang setelah program ditutup.

<a id="struktur-repositori"></a>
## <img src="https://api.iconify.design/lucide/folder-tree.svg?color=%230969da" width="20" height="20" align="top" alt=""> Struktur Repositori

```
.
├── mini_project_perpustakaan.cpp
└── README.md
```
