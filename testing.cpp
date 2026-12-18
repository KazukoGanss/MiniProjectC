// Dev C++ > Tools > Compiler Options > linker: -lgdiplus -lgdi32 -mwindows
#include <windows.h>
#include <gdiplus.h>
#include <sstream>
#include <vector>
#include <cstdlib>
#include <cmath>
#include <iostream>
#include <string>
#include <ctime>
using namespace std;

const int MAKS_BUKU = 200;
const int MAKS_ANGGOTA = 50;
const int MAKS_PINJAM = 5;
const int MAKS_ANTRIAN = 100;
const int MAKS_RIWAYAT = 100;
const int MAKS_UJI = 5000;

const int KRITERIA_KODE = 1;
const int KRITERIA_JUDUL = 2;
const int KRITERIA_TAHUN = 3;
const int KRITERIA_POPULER = 4;

const int ALGO_BUBBLE = 1;
const int ALGO_SELECTION = 2;
const int ALGO_MERGE = 3;
const int ALGO_QUICK = 4;

struct Buku {
    string kode;
    string judul;
    string penulis;
    int tahun;
    bool dipinjam;
    int jumlahPinjam;
};

struct Anggota {
    int id;
    string nama;
    int jumlahPinjam;
    string daftarKode[MAKS_PINJAM];
};

struct Transaksi {
    int idAnggota;
    string kode;
};

Buku buku[MAKS_BUKU];
int jumlahBuku = 0;

Anggota anggota[MAKS_ANGGOTA];
int jumlahAnggota = 0;
int idAnggotaBerikut = 1;

Transaksi antrian[MAKS_ANTRIAN];
int jumlahAntrian = 0;

Transaksi riwayat[MAKS_RIWAYAT];
int jumlahRiwayat = 0;

Buku dataUji[MAKS_UJI];
Buku salinan[MAKS_UJI];
Buku bantu[MAKS_UJI];

long long jumlahBanding = 0;
long long benih = 12345;

string angkaKeString(long long x) {
    if (x == 0) {
        return "0";
    }
    bool negatif = false;
    if (x < 0) {
        negatif = true;
        x = -x;
    }
    string hasil = "";
    while (x > 0) {
        hasil = char('0' + x % 10) + hasil;
        x = x / 10;
    }
    if (negatif) {
        hasil = "-" + hasil;
    }
    return hasil;
}

string desimalKeString(double x, int digit) {
    if (x < 0) {
        x = 0;
    }
    long long pengali = 1;
    for (int i = 0; i < digit; i++) {
        pengali = pengali * 10;
    }
    long long bulat = (long long)(x * pengali + 0.5);
    string depan = angkaKeString(bulat / pengali);
    string belakang = angkaKeString(bulat % pengali);
    while ((int)belakang.length() < digit) {
        belakang = "0" + belakang;
    }
    return depan + "." + belakang;
}

string rataKiri(string teks, int lebar) {
    while ((int)teks.length() < lebar) {
        teks += ' ';
    }
    return teks;
}

string hurufKecil(string s) {
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] >= 'A' && s[i] <= 'Z') {
            s[i] = char(s[i] + 32);
        }
    }
    return s;
}

string hurufBesar(string s) {
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] >= 'a' && s[i] <= 'z') {
            s[i] = char(s[i] - 32);
        }
    }
    return s;
}

string pangkas(string s) {
    int awal = 0;
    int akhir = (int)s.length() - 1;
    while (awal <= akhir && (s[awal] == ' ' || s[awal] == '\t' || s[awal] == '\r')) {
        awal++;
    }
    while (akhir >= awal && (s[akhir] == ' ' || s[akhir] == '\t' || s[akhir] == '\r')) {
        akhir--;
    }
    if (awal > akhir) {
        return "";
    }
    return s.substr(awal, akhir - awal + 1);
}

int acak(int batas) {
    benih = (benih * 1103515245LL + 12345LL) % 2147483648LL;
    return (int)((benih / 65536) % batas);
}

string namaAlgoritma(int algoritma) {
    if (algoritma == ALGO_BUBBLE) {
        return "Bubble Sort";
    } else if (algoritma == ALGO_SELECTION) {
        return "Selection Sort";
    } else if (algoritma == ALGO_MERGE) {
        return "Merge Sort";
    }
    return "Quick Sort";
}

string namaKriteria(int kriteria) {
    if (kriteria == KRITERIA_KODE) {
        return "kode buku";
    } else if (kriteria == KRITERIA_JUDUL) {
        return "judul buku";
    } else if (kriteria == KRITERIA_TAHUN) {
        return "tahun terbit";
    }
    return "jumlah peminjaman";
}

void tukar(Buku &a, Buku &b) {
    Buku temp = a;
    a = b;
    b = temp;
}

bool lebihKecil(const Buku &a, const Buku &b, int kriteria) {
    jumlahBanding++;
    if (kriteria == KRITERIA_JUDUL) {
        string ja = hurufKecil(a.judul);
        string jb = hurufKecil(b.judul);
        if (ja != jb) {
            return ja < jb;
        }
    } else if (kriteria == KRITERIA_TAHUN) {
        if (a.tahun != b.tahun) {
            return a.tahun < b.tahun;
        }
    } else if (kriteria == KRITERIA_POPULER) {
        if (a.jumlahPinjam != b.jumlahPinjam) {
            return a.jumlahPinjam > b.jumlahPinjam;
        }
    }
    return a.kode < b.kode;
}

void bubbleSort(Buku a[], int n, int kriteria) {
    for (int i = 0; i < n - 1; i++) {
        bool adaTukar = false;
        for (int j = 0; j < n - 1 - i; j++) {
            if (lebihKecil(a[j + 1], a[j], kriteria)) {
                tukar(a[j], a[j + 1]);
                adaTukar = true;
            }
        }
        if (!adaTukar) {
            break;
        }
    }
}

void selectionSort(Buku a[], int n, int kriteria) {
    for (int i = 0; i < n - 1; i++) {
        int indeksMin = i;
        for (int j = i + 1; j < n; j++) {
            if (lebihKecil(a[j], a[indeksMin], kriteria)) {
                indeksMin = j;
            }
        }
        if (indeksMin != i) {
            tukar(a[i], a[indeksMin]);
        }
    }
}

void gabung(Buku a[], int kiri, int tengah, int kanan, int kriteria) {
    int i = kiri;
    int j = tengah + 1;
    int k = kiri;
    while (i <= tengah && j <= kanan) {
        if (lebihKecil(a[j], a[i], kriteria)) {
            bantu[k] = a[j];
            j++;
        } else {
            bantu[k] = a[i];
            i++;
        }
        k++;
    }
    while (i <= tengah) {
        bantu[k] = a[i];
        i++;
        k++;
    }
    while (j <= kanan) {
        bantu[k] = a[j];
        j++;
        k++;
    }
    for (k = kiri; k <= kanan; k++) {
        a[k] = bantu[k];
    }
}

void mergeSort(Buku a[], int kiri, int kanan, int kriteria) {
    if (kiri < kanan) {
        int tengah = kiri + (kanan - kiri) / 2;
        mergeSort(a, kiri, tengah, kriteria);
        mergeSort(a, tengah + 1, kanan, kriteria);
        gabung(a, kiri, tengah, kanan, kriteria);
    }
}

int partisi(Buku a[], int kiri, int kanan, int kriteria) {
    int tengah = kiri + (kanan - kiri) / 2;
    tukar(a[tengah], a[kanan]);
    Buku pivot = a[kanan];
    int i = kiri - 1;
    for (int j = kiri; j < kanan; j++) {
        if (lebihKecil(a[j], pivot, kriteria)) {
            i++;
            tukar(a[i], a[j]);
        }
    }
    tukar(a[i + 1], a[kanan]);
    return i + 1;
}

void quickSort(Buku a[], int kiri, int kanan, int kriteria) {
    if (kiri < kanan) {
        int p = partisi(a, kiri, kanan, kriteria);
        quickSort(a, kiri, p - 1, kriteria);
        quickSort(a, p + 1, kanan, kriteria);
    }
}

void urutkan(Buku a[], int n, int algoritma, int kriteria) {
    if (n < 2) {
        return;
    }
    switch (algoritma) {
        case ALGO_BUBBLE:
            bubbleSort(a, n, kriteria);
            break;
        case ALGO_SELECTION:
            selectionSort(a, n, kriteria);
            break;
        case ALGO_MERGE:
            mergeSort(a, 0, n - 1, kriteria);
            break;
        case ALGO_QUICK:
            quickSort(a, 0, n - 1, kriteria);
            break;
    }
}

bool terurutKode(Buku a[], int n) {
    for (int i = 1; i < n; i++) {
        if (a[i].kode < a[i - 1].kode) {
            return false;
        }
    }
    return true;
}

int cariLinearKode(Buku a[], int n, const string &kode, long long &langkah) {
    for (int i = 0; i < n; i++) {
        langkah++;
        if (a[i].kode == kode) {
            return i;
        }
    }
    return -1;
}

int cariBinaryKode(Buku a[], int n, const string &kode, long long &langkah) {
    int low = 0;
    int high = n - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        langkah++;
        if (a[mid].kode == kode) {
            return mid;
        } else if (a[mid].kode < kode) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

int cariLinearJudul(Buku a[], int n, const string &judul, int hasil[], long long &langkah) {
    string target = hurufKecil(judul);
    int jumlah = 0;
    for (int i = 0; i < n; i++) {
        langkah++;
        if (hurufKecil(a[i].judul) == target) {
            hasil[jumlah] = i;
            jumlah++;
        }
    }
    return jumlah;
}

bool tambahBuku(const string &kode, const string &judul, const string &penulis, int tahun) {
    if (jumlahBuku >= MAKS_BUKU) {
        return false;
    }
    buku[jumlahBuku].kode = kode;
    buku[jumlahBuku].judul = judul;
    buku[jumlahBuku].penulis = penulis;
    buku[jumlahBuku].tahun = tahun;
    buku[jumlahBuku].dipinjam = false;
    buku[jumlahBuku].jumlahPinjam = 0;
    jumlahBuku++;
    return true;
}

int cariAnggota(int id) {
    for (int i = 0; i < jumlahAnggota; i++) {
        if (anggota[i].id == id) {
            return i;
        }
    }
    return -1;
}

int tambahAnggota(const string &nama) {
    if (jumlahAnggota >= MAKS_ANGGOTA) {
        return 0;
    }
    int id = idAnggotaBerikut;
    anggota[jumlahAnggota].id = id;
    anggota[jumlahAnggota].nama = nama;
    anggota[jumlahAnggota].jumlahPinjam = 0;
    jumlahAnggota++;
    idAnggotaBerikut++;
    return id;
}

bool anggotaMemegang(int indeksAnggota, const string &kode) {
    for (int i = 0; i < anggota[indeksAnggota].jumlahPinjam; i++) {
        if (anggota[indeksAnggota].daftarKode[i] == kode) {
            return true;
        }
    }
    return false;
}

void hapusPinjamAnggota(int indeksAnggota, const string &kode) {
    int n = anggota[indeksAnggota].jumlahPinjam;
    int posisi = -1;
    for (int i = 0; i < n; i++) {
        if (anggota[indeksAnggota].daftarKode[i] == kode) {
            posisi = i;
            break;
        }
    }
    if (posisi == -1) {
        return;
    }
    for (int i = posisi; i < n - 1; i++) {
        anggota[indeksAnggota].daftarKode[i] = anggota[indeksAnggota].daftarKode[i + 1];
    }
    anggota[indeksAnggota].daftarKode[n - 1] = "";
    anggota[indeksAnggota].jumlahPinjam = n - 1;
}

int posisiAntrian(int idAnggota, const string &kode) {
    for (int i = 0; i < jumlahAntrian; i++) {
        if (antrian[i].idAnggota == idAnggota && antrian[i].kode == kode) {
            return i;
        }
    }
    return -1;
}

int hitungAntrianBuku(const string &kode) {
    int jumlah = 0;
    for (int i = 0; i < jumlahAntrian; i++) {
        if (antrian[i].kode == kode) {
            jumlah++;
        }
    }
    return jumlah;
}

bool masukAntrian(int idAnggota, const string &kode) {
    if (jumlahAntrian >= MAKS_ANTRIAN) {
        return false;
    }
    antrian[jumlahAntrian].idAnggota = idAnggota;
    antrian[jumlahAntrian].kode = kode;
    jumlahAntrian++;
    return true;
}

void hapusAntrian(int posisi) {
    for (int i = posisi; i < jumlahAntrian - 1; i++) {
        antrian[i] = antrian[i + 1];
    }
    jumlahAntrian--;
}

void pushRiwayat(int idAnggota, const string &kode) {
    if (jumlahRiwayat >= MAKS_RIWAYAT) {
        for (int i = 0; i < jumlahRiwayat - 1; i++) {
            riwayat[i] = riwayat[i + 1];
        }
        jumlahRiwayat--;
    }
    riwayat[jumlahRiwayat].idAnggota = idAnggota;
    riwayat[jumlahRiwayat].kode = kode;
    jumlahRiwayat++;
}

void pinjamLangsung(int indeksAnggota, int indeksBuku) {
    buku[indeksBuku].dipinjam = true;
    buku[indeksBuku].jumlahPinjam++;
    int n = anggota[indeksAnggota].jumlahPinjam;
    anggota[indeksAnggota].daftarKode[n] = buku[indeksBuku].kode;
    anggota[indeksAnggota].jumlahPinjam = n + 1;
    pushRiwayat(anggota[indeksAnggota].id, buku[indeksBuku].kode);
}

bool prosesPinjam(int idAnggota, const string &kode) {
    int ia = cariAnggota(idAnggota);
    if (ia == -1) {
        cout << "Anggota tidak ditemukan.\n";
        return false;
    }
    long long langkah = 0;
    int ib = cariLinearKode(buku, jumlahBuku, kode, langkah);
    if (ib == -1) {
        cout << "Buku dengan kode " << kode << " tidak ditemukan.\n";
        return false;
    }
    if (anggotaMemegang(ia, kode)) {
        cout << "Anggota ini sudah meminjam buku tersebut.\n";
        return false;
    }
    if (!buku[ib].dipinjam) {
        if (anggota[ia].jumlahPinjam >= MAKS_PINJAM) {
            cout << "Batas peminjaman tercapai (maksimal " << MAKS_PINJAM << " buku per anggota).\n";
            return false;
        }
        pinjamLangsung(ia, ib);
        cout << "Buku berhasil dipinjam oleh " << anggota[ia].nama << ".\n";
        return true;
    }
    if (posisiAntrian(idAnggota, kode) != -1) {
        cout << "Anggota ini sudah berada dalam antrian untuk buku tersebut.\n";
        return false;
    }
    if (!masukAntrian(idAnggota, kode)) {
        cout << "Antrian penuh. Silakan coba lagi nanti.\n";
        return false;
    }
    cout << "Buku sedang dipinjam. " << anggota[ia].nama << " masuk antrian tunggu (urutan ke-"
         << hitungAntrianBuku(kode) << " untuk buku ini).\n";
    return false;
}

void prosesAntrian(const string &kode) {
    long long langkah = 0;
    int ib = cariLinearKode(buku, jumlahBuku, kode, langkah);
    if (ib == -1 || buku[ib].dipinjam) {
        return;
    }
    for (int i = 0; i < jumlahAntrian; i++) {
        if (antrian[i].kode == kode) {
            int ia = cariAnggota(antrian[i].idAnggota);
            if (ia != -1 && anggota[ia].jumlahPinjam < MAKS_PINJAM && !anggotaMemegang(ia, kode)) {
                hapusAntrian(i);
                pinjamLangsung(ia, ib);
                cout << "Antrian diproses: buku \"" << buku[ib].judul << "\" otomatis dipinjam oleh "
                     << anggota[ia].nama << ".\n";
                return;
            }
        }
    }
}

bool prosesKembali(int idAnggota, const string &kode) {
    int ia = cariAnggota(idAnggota);
    if (ia == -1) {
        cout << "Anggota tidak ditemukan.\n";
        return false;
    }
    long long langkah = 0;
    int ib = cariLinearKode(buku, jumlahBuku, kode, langkah);
    if (ib == -1) {
        cout << "Buku dengan kode " << kode << " tidak ditemukan.\n";
        return false;
    }
    if (!anggotaMemegang(ia, kode)) {
        cout << "Anggota ini tidak sedang meminjam buku tersebut.\n";
        return false;
    }
    buku[ib].dipinjam = false;
    hapusPinjamAnggota(ia, kode);
    cout << "Buku \"" << buku[ib].judul << "\" berhasil dikembalikan oleh " << anggota[ia].nama << ".\n";
    prosesAntrian(kode);
    // Jatah pinjam anggota ini berkurang, jadi antrian buku lain yang tertunda ikut diperiksa
    for (int i = 0; i < jumlahBuku; i++) {
        prosesAntrian(buku[i].kode);
    }
    return true;
}

void tampilBuku(const Buku &b) {
    cout << "Kode: " << b.kode << " | Judul: " << b.judul << " | Penulis: " << b.penulis
         << " | Tahun: " << b.tahun << " | Status: " << (b.dipinjam ? "Dipinjam" : "Tersedia")
         << " | Dipinjam: " << b.jumlahPinjam << " kali" << endl;
}

void tampilSemuaBuku() {
    if (jumlahBuku == 0) {
        cout << "\nData buku masih kosong.\n";
        return;
    }
    cout << "\n=== Daftar Buku (" << jumlahBuku << " buku) ===\n";
    for (int i = 0; i < jumlahBuku; i++) {
        cout << i + 1 << ". ";
        tampilBuku(buku[i]);
    }
}

void tampilAntrian() {
    if (jumlahAntrian == 0) {
        cout << "\nTidak ada anggota dalam antrian tunggu.\n";
        return;
    }
    cout << "\n=== Antrian Tunggu (Queue) ===\n";
    long long langkah = 0;
    for (int i = 0; i < jumlahAntrian; i++) {
        int ia = cariAnggota(antrian[i].idAnggota);
        int ib = cariLinearKode(buku, jumlahBuku, antrian[i].kode, langkah);
        cout << i + 1 << ". Anggota: " << anggota[ia].nama << " (ID: " << antrian[i].idAnggota
             << ") menunggu buku " << antrian[i].kode << " - " << buku[ib].judul << endl;
    }
}

void tampilRiwayat() {
    if (jumlahRiwayat == 0) {
        cout << "\nBelum ada riwayat peminjaman.\n";
        return;
    }
    cout << "\n=== Riwayat Peminjaman Terakhir (Stack) ===\n";
    long long langkah = 0;
    int nomor = 1;
    for (int i = jumlahRiwayat - 1; i >= 0 && nomor <= 10; i--) {
        int ia = cariAnggota(riwayat[i].idAnggota);
        int ib = cariLinearKode(buku, jumlahBuku, riwayat[i].kode, langkah);
        cout << nomor << ". " << anggota[ia].nama << " meminjam " << riwayat[i].kode
             << " - " << buku[ib].judul << endl;
        nomor++;
    }
}

void batalkanPinjamTerakhir() {
    cout << "\n=== Batalkan Peminjaman Terakhir (Undo) ===\n";
    if (jumlahRiwayat == 0) {
        cout << "Tidak ada peminjaman yang dapat dibatalkan.\n";
        return;
    }
    Transaksi terakhir = riwayat[jumlahRiwayat - 1];
    jumlahRiwayat--;
    int ia = cariAnggota(terakhir.idAnggota);
    if (ia != -1 && anggotaMemegang(ia, terakhir.kode)) {
        // Peminjaman yang dibatalkan tidak dihitung pada buku terpopuler
        long long langkah = 0;
        int ib = cariLinearKode(buku, jumlahBuku, terakhir.kode, langkah);
        buku[ib].jumlahPinjam--;
        prosesKembali(terakhir.idAnggota, terakhir.kode);
    } else {
        cout << "Peminjaman tersebut sudah dikembalikan sebelumnya. Riwayat dihapus.\n";
    }
}

void tampilPopuler() {
    int n = 0;
    Buku temp[MAKS_BUKU];
    for (int i = 0; i < jumlahBuku; i++) {
        if (buku[i].jumlahPinjam > 0) {
            temp[n] = buku[i];
            n++;
        }
    }
    if (n == 0) {
        cout << "\nBelum ada buku yang pernah dipinjam.\n";
        return;
    }
    selectionSort(temp, n, KRITERIA_POPULER);
    cout << "\n=== Buku Terpopuler ===\n";
    for (int i = 0; i < n && i < 5; i++) {
        cout << i + 1 << ". ";
        tampilBuku(temp[i]);
    }
}

void tampilAnggota() {
    if (jumlahAnggota == 0) {
        cout << "\nBelum ada anggota terdaftar.\n";
        return;
    }
    cout << "\n=== Daftar Anggota ===\n";
    long long langkah = 0;
    for (int i = 0; i < jumlahAnggota; i++) {
        cout << "ID: " << anggota[i].id << " | Nama: " << anggota[i].nama
             << " | Buku dipinjam: " << anggota[i].jumlahPinjam << endl;
        for (int j = 0; j < anggota[i].jumlahPinjam; j++) {
            int ib = cariLinearKode(buku, jumlahBuku, anggota[i].daftarKode[j], langkah);
            cout << "   - " << anggota[i].daftarKode[j] << " - " << buku[ib].judul << endl;
        }
    }
}

void salinData(Buku asal[], Buku tujuan[], int n) {
    for (int i = 0; i < n; i++) {
        tujuan[i] = asal[i];
    }
}

void isiDataUji(int n) {
    benih = 12345;
    for (int i = 0; i < n; i++) {
        string nomor = angkaKeString(i + 1);
        while ((int)nomor.length() < 4) {
            nomor = "0" + nomor;
        }
        dataUji[i].kode = "K" + nomor;
        dataUji[i].judul = "Judul " + nomor;
        dataUji[i].penulis = "Penulis " + angkaKeString(i % 50 + 1);
        dataUji[i].tahun = 1980 + i % 47;
        dataUji[i].dipinjam = false;
        dataUji[i].jumlahPinjam = 0;
    }
    for (int i = n - 1; i > 0; i--) {
        int j = acak(i + 1);
        tukar(dataUji[i], dataUji[j]);
    }
}

double hitungMs(clock_t mulai, clock_t selesai) {
    return double(selesai - mulai) * 1000.0 / CLOCKS_PER_SEC;
}

void ukurSorting(int n) {
    int ulangan = 1;
    if (n <= 100) {
        ulangan = 100;
    } else if (n <= 1000) {
        ulangan = 5;
    }
    isiDataUji(n);
    clock_t mulaiSalin = clock();
    for (int r = 0; r < ulangan; r++) {
        salinData(dataUji, salinan, n);
    }
    clock_t selesaiSalin = clock();
    double waktuSalin = hitungMs(mulaiSalin, selesaiSalin);
    for (int algoritma = ALGO_BUBBLE; algoritma <= ALGO_QUICK; algoritma++) {
        jumlahBanding = 0;
        clock_t mulai = clock();
        for (int r = 0; r < ulangan; r++) {
            salinData(dataUji, salinan, n);
            urutkan(salinan, n, algoritma, KRITERIA_KODE);
        }
        clock_t selesai = clock();
        double waktu = (hitungMs(mulai, selesai) - waktuSalin) / ulangan;
        long long banding = jumlahBanding / ulangan;
        cout << rataKiri(angkaKeString(n), 8) << rataKiri(namaAlgoritma(algoritma), 17)
             << rataKiri(desimalKeString(waktu, 3), 14) << rataKiri(angkaKeString(banding), 15)
             << (terurutKode(salinan, n) ? "Ya" : "TIDAK") << endl;
    }
}

void ukurSearching(int n) {
    isiDataUji(n);
    salinData(dataUji, salinan, n);
    urutkan(salinan, n, ALGO_MERGE, KRITERIA_KODE);
    string target = "ZZZZZ";
    long long langkahLinear = 0;
    long long langkahBinary = 0;
    cariLinearKode(salinan, n, target, langkahLinear);
    cariBinaryKode(salinan, n, target, langkahBinary);
    int ulanganLinear = 2000000 / n;
    int ulanganBinary = 200000;
    long long abaikan = 0;
    clock_t mulai = clock();
    for (int r = 0; r < ulanganLinear; r++) {
        cariLinearKode(salinan, n, target, abaikan);
    }
    clock_t selesai = clock();
    double waktuLinear = hitungMs(mulai, selesai) * 1000.0 / ulanganLinear;
    mulai = clock();
    for (int r = 0; r < ulanganBinary; r++) {
        cariBinaryKode(salinan, n, target, abaikan);
    }
    selesai = clock();
    double waktuBinary = hitungMs(mulai, selesai) * 1000.0 / ulanganBinary;
    cout << rataKiri(angkaKeString(n), 8) << rataKiri("Linear Search", 17)
         << rataKiri(angkaKeString(langkahLinear), 12) << desimalKeString(waktuLinear, 3) << endl;
    cout << rataKiri("", 8) << rataKiri("Binary Search", 17)
         << rataKiri(angkaKeString(langkahBinary), 12) << desimalKeString(waktuBinary, 3) << endl;
}

void analisisPerforma() {
    int ukuran[3] = {100, 1000, 5000};
    cout << "\n=== Analisis Performa Sorting dan Searching ===\n";
    cout << "Data uji: kode buku acak (urutan diacak), 3 ukuran data. Mohon tunggu...\n";
    cout << "\n--- Sorting berdasarkan kode buku ---\n";
    cout << rataKiri("n", 8) << rataKiri("Algoritma", 17) << rataKiri("Waktu (ms)", 14)
         << rataKiri("Perbandingan", 15) << "Terurut" << endl;
    for (int i = 0; i < 3; i++) {
        ukurSorting(ukuran[i]);
    }
    cout << "\n--- Searching pada data terurut (target tidak ditemukan = kasus terburuk) ---\n";
    cout << rataKiri("n", 8) << rataKiri("Algoritma", 17) << rataKiri("Langkah", 12)
         << "Waktu per pencarian (mikrodetik)" << endl;
    for (int i = 0; i < 3; i++) {
        ukurSearching(ukuran[i]);
    }
    cout << "\nCatatan: Bubble/Selection Sort O(n^2), Merge/Quick Sort O(n log n),\n";
    cout << "Linear Search O(n), Binary Search O(log n) dan wajib data terurut.\n";
}

void isiDataContoh() {
    cout << "Memuat data contoh...\n";
    tambahBuku("B001", "Laut Bercerita", "Leila S. Chudori", 2017);
    tambahBuku("B002", "Seporsi Mie Ayam Sebelum Mati", "Brian Khrisna", 2025);
    tambahBuku("B003", "Pareidolia", "Tere Liye", 2026);
    tambahBuku("B004", "Sang Eksekutor", "Tere Liye", 2026);
    tambahBuku("B005", "3726 MDPL", "Nurwina Sari", 2024);
    tambahBuku("B006", "Dream Notes: Kilau & Gadang di Dunia Imaji", "J.S. Khairen", 2026);
    tambahBuku("B007", "Funiculi Funicula", "Toshikazu Kawaguchi", 2021);
    tambahBuku("B008", "Filosofi Teras", "Henry Manampiring", 2018);
    tambahAnggota("Alice Johnson");
    tambahAnggota("Bob Smith");
    tambahAnggota("Charlie Brown");
    tambahAnggota("Diana Prince");
    cout << "Data contoh berhasil dimuat.\n";
}

// ===================== BAGIAN GUI (Win32 + GDI+) =====================
namespace G = Gdiplus;

const int LEBAR = 1060, TINGGI = 640, JUMLAH_TOMBOL = 20, BARIS_TAMPIL = 20;
const int BW = LEBAR / 16, BH = TINGGI / 16;
enum { BTN_AWAL = 101, BTN_URUT = 113, CHIP_KRITERIA = 201, CHIP_ALGO = 211 };
enum { E_KODE, E_JUDUL, E_PENULIS, E_TAHUN, E_ID, E_NAMA, JUMLAH_ISIAN };

struct Tombol { int x, y, w, h, id; string nama; float sorot, tekan, pilih; };
struct Gumpalan { float cx, cy, ax, ay, fx, fy, r; int kr, kh, kb, a; };

const Gumpalan GUMPALAN[5] = {
    {200, 120, 160, 90, 0.31f, 0.23f, 330, 255, 255, 255, 70},
    {880, 140, 150, 110, 0.27f, 0.35f, 300, 210, 210, 210, 62},
    {560, 360, 260, 120, 0.19f, 0.29f, 340, 235, 235, 235, 55},
    {250, 560, 200, 70, 0.23f, 0.41f, 280, 190, 190, 190, 60},
    {900, 540, 170, 90, 0.33f, 0.21f, 290, 255, 255, 255, 58}
};

HWND jendela, isian[JUMLAH_ISIAN];
HBRUSH kuasIsian;
HFONT fontUI;
G::Bitmap *latar, *kecil, *kecil2, *buram;
G::Graphics *gl, *gk, *gk2, *gb;
G::Font *fJudul, *fSub, *fLabel, *fTombol, *fMono;
G::StringFormat *fmtKiri, *fmtTengah, *fmtKanan;
Tombol daftarTombol[JUMLAH_TOMBOL];
vector<string> baris;
int kriteriaPilih = 0, algoPilih = 0, hoverIdx = -1, tekanIdx = -1, gulung = 0, fokusLama = -1;
float mouseX = -100, mouseY = -100, cahayaX = -100, cahayaY = -100;
float fokusAnim[JUMLAH_ISIAN], denyut[JUMLAH_ISIAN], cahayaAlfa = 0, riak = 1.0f, riakX = 0, riakY = 0, gulungF = 0, masuk = 1.0f, tAnim = 0;
bool kursorAda = false, melacak = false;
double waktuMulai, waktuLalu;

double detik() {
    LARGE_INTEGER a, f;
    QueryPerformanceCounter(&a);
    QueryPerformanceFrequency(&f);
    return (double)a.QuadPart / (double)f.QuadPart;
}

wstring lebar(const string &s) {
    wstring w;
    for (size_t i = 0; i < s.length(); i++) w += (wchar_t)(unsigned char)s[i];
    return w;
}

G::Color wr(int a, int r, int g, int b) { return G::Color((BYTE)a, (BYTE)r, (BYTE)g, (BYTE)b); }

void jalur(G::GraphicsPath &p, float x, float y, float w, float h, float r) {
    float d = r * 2;
    p.AddArc(x, y, d, d, 180.0f, 90.0f);
    p.AddArc(x + w - d, y, d, d, 270.0f, 90.0f);
    p.AddArc(x + w - d, y + h - d, d, d, 0.0f, 90.0f);
    p.AddArc(x, y + h - d, d, d, 90.0f, 90.0f);
    p.CloseFigure();
}

// Cahaya lembut berbentuk lingkaran (pusat terang, tepi transparan)
void cahaya(G::Graphics *g, float x, float y, float r, int kr, int kh, int kb, int a, bool halus = false) {
    G::GraphicsPath p;
    p.AddEllipse(x - r, y - r, r * 2, r * 2);
    G::PathGradientBrush pb(&p);
    pb.SetCenterColor(wr(a, kr, kh, kb));
    G::Color tepi = wr(0, kr, kh, kb);
    INT n = 1;
    pb.SetSurroundColors(&tepi, &n);
    if (halus) {
        float faktor[4] = { 0.0f, 0.12f, 0.5f, 1.0f };
        float posisi[4] = { 0.0f, 0.3f, 0.6f, 1.0f };
        pb.SetBlend(faktor, posisi, 4);
    }
    g->FillPath(&pb, &p);
}

void skala(G::Graphics *g, G::Bitmap *sumber, int sw, int sh) {
    G::ImageAttributes ia;
    ia.SetWrapMode(G::WrapModeTileFlipXY);
    g->DrawImage(sumber, G::Rect(0, 0, LEBAR, TINGGI), 0, 0, sw, sh, G::UnitPixel, &ia);
}

void tulis(const string &s, G::Font *f, float x, float y, float w, float h, G::StringFormat *fm, int alfa) {
    G::SolidBrush b(wr(alfa, 255, 255, 255));
    gl->DrawString(lebar(s).c_str(), -1, f, G::RectF(x, y, w, h), fm, &b);
}

// ---------- Bintang dan rasi ----------
const int JUMLAH_BINTANG = 700, JUMLAH_GRUP = 8;
const float GX = 650.0f, GY = 330.0f, R_AKTIF = 34.0f, R_LEPAS = 95.0f, JARAK_RASI = 260.0f;
const float UKURAN_GRUP[JUMLAH_GRUP] = { 1.1f, 1.3f, 1.5f, 1.7f, 1.9f, 2.4f, 2.9f, 3.4f };
const int ALFA_GRUP[JUMLAH_GRUP] = { 110, 135, 160, 185, 205, 225, 240, 255 };
struct Bintang { float r, sudut, x, y; int grup; bool terang, on; float aktif, garis; int hubung; };
Bintang bt[JUMLAH_BINTANG];
int bintangAkhir = -1;

float acak01() { return (float)rand() / (float)RAND_MAX; }

// Galaksi spiral dua lengan + inti terang + bintang tersebar
void buatBintang() {
    srand((unsigned)GetTickCount());
    for (int i = 0; i < JUMLAH_BINTANG; i++) {
        Bintang &b = bt[i];
        int jenis = i % 10;
        if (jenis < 6) {
            float u = (float)pow(acak01(), 0.8f);
            b.r = 40.0f + 480.0f * u;
            b.sudut = (i % 2) * 3.14159f + 2.9f * (float)log(1.0f + b.r / 40.0f) + (acak01() - 0.5f) * (0.7f - 0.4f * u);
        } else if (jenis < 8) {
            b.r = 70.0f * (float)pow(acak01(), 1.6f);
            b.sudut = acak01() * 6.2832f;
        } else {
            b.r = -1.0f;
            b.sudut = 0.0f;
            b.x = acak01() * LEBAR;
            b.y = acak01() * TINGGI;
        }
        b.terang = (i % 6 == 0);
        b.grup = b.terang ? 5 + (i / 6) % 3 : (i / 3) % 5;
        b.on = false;
        b.aktif = 0.0f;
        b.garis = 0.0f;
        b.hubung = -1;
    }
}

void gambarBintang(float t) {
    for (int i = 0; i < JUMLAH_BINTANG; i++) {
        Bintang &b = bt[i];
        if (b.r < 0) continue;
        float a = b.sudut + t * 0.045f * 140.0f / (b.r + 70.0f);
        b.x = GX + b.r * (float)cos(a);
        b.y = GY + b.r * 0.66f * (float)sin(a);
    }
    cahaya(gl, GX, GY, 170.0f, 255, 255, 255, 80, true);
    cahaya(gl, GX, GY, 46.0f, 255, 255, 255, 150, true);
    cahaya(gk2, GX / 16.0f, GY / 16.0f, 10.0f, 255, 255, 255, 120, true);
    static G::RectF kotak[JUMLAH_BINTANG];
    for (int g = 0; g < JUMLAH_GRUP; g++) {
        int n = 0;
        float s = UKURAN_GRUP[g];
        for (int i = 0; i < JUMLAH_BINTANG; i++) {
            if (bt[i].grup == g) kotak[n++] = G::RectF(bt[i].x - s / 2, bt[i].y - s / 2, s, s);
        }
        float kedip = 0.65f + 0.35f * (float)sin(t * (1.1f + 0.3f * g) + g * 1.7f);
        G::SolidBrush sikat(wr((int)(ALFA_GRUP[g] * kedip), 255, 255, 255));
        if (n > 0) gl->FillRectangles(&sikat, kotak, n);
        if (g >= 6) {
            G::SolidBrush halo(wr((int)(34 * kedip), 255, 255, 255));
            for (int i = 0; i < JUMLAH_BINTANG; i++) {
                if (bt[i].grup == g) gl->FillEllipse(&halo, bt[i].x - 6.0f, bt[i].y - 6.0f, 12.0f, 12.0f);
            }
        }
        if (g >= 5) {
            G::SolidBrush titikBuram(wr(140, 255, 255, 255));
            for (int i = 0; i < JUMLAH_BINTANG; i++) {
                if (bt[i].grup == g) gk2->FillEllipse(&titikBuram, bt[i].x / 16.0f - 0.8f, bt[i].y / 16.0f - 0.8f, 1.6f, 1.6f);
            }
        }
    }
}

float jarak2(const Bintang &b) {
    float dx = b.x - mouseX, dy = b.y - mouseY;
    return dx * dx + dy * dy;
}

// Kursor mengaktifkan bintang terang terdekat dan menyambungkannya ke bintang aktif sebelumnya.
// Bintang yang ditinggalkan kursor dilepas, garisnya ditarik kembali.
void perbaruiRasi(float dt) {
    if (kursorAda) {
        int terbaik = -1;
        float dMin = R_AKTIF * R_AKTIF;
        for (int i = 0; i < JUMLAH_BINTANG; i++) {
            if (bt[i].terang && !bt[i].on && jarak2(bt[i]) < dMin) {
                dMin = jarak2(bt[i]);
                terbaik = i;
            }
        }
        if (terbaik >= 0) {
            Bintang &b = bt[terbaik];
            b.on = true;
            b.hubung = -1;
            b.garis = 0.0f;
            if (bintangAkhir >= 0 && bt[bintangAkhir].on) {
                float dx = b.x - bt[bintangAkhir].x, dy = b.y - bt[bintangAkhir].y;
                if (dx * dx + dy * dy < JARAK_RASI * JARAK_RASI) b.hubung = bintangAkhir;
            }
            bintangAkhir = terbaik;
        }
    }
    float lj = 1.0f - (float)exp(-dt * 10.0f);
    for (int i = 0; i < JUMLAH_BINTANG; i++) {
        Bintang &b = bt[i];
        if (b.on && (!kursorAda || jarak2(b) > R_LEPAS * R_LEPAS)) {
            b.on = false;
            if (bintangAkhir == i) bintangAkhir = -1;
        }
        b.aktif += ((b.on ? 1.0f : 0.0f) - b.aktif) * lj;
        if (b.hubung >= 0) {
            bool hidup = b.on && bt[b.hubung].on;
            b.garis += (hidup ? 1.0f : -1.0f) * dt * 3.0f;
            if (b.garis > 1.0f) b.garis = 1.0f;
            if (b.garis <= 0.0f) {
                b.garis = 0.0f;
                if (!hidup) b.hubung = -1;
            }
        }
    }
}

void gambarRasi() {
    for (int i = 0; i < JUMLAH_BINTANG; i++) {
        const Bintang &b = bt[i];
        if (b.hubung >= 0 && b.garis > 0.0f) {
            const Bintang &c = bt[b.hubung];
            float p = 1.0f - (1.0f - b.garis) * (1.0f - b.garis) * (1.0f - b.garis);
            G::Pen garis(wr((int)(185 * p), 255, 255, 255), 1.3f);
            gl->DrawLine(&garis, c.x, c.y, c.x + (b.x - c.x) * p, c.y + (b.y - c.y) * p);
        }
    }
    for (int i = 0; i < JUMLAH_BINTANG; i++) {
        const Bintang &b = bt[i];
        if (b.aktif <= 0.02f) continue;
        float a = b.aktif, rr = 5.0f + 3.0f * a;
        G::SolidBrush halo(wr((int)(48 * a), 255, 255, 255));
        gl->FillEllipse(&halo, b.x - 13.0f, b.y - 13.0f, 26.0f, 26.0f);
        G::Pen cincinAktif(wr((int)(150 * a), 255, 255, 255), 1.0f);
        gl->DrawEllipse(&cincinAktif, b.x - rr, b.y - rr, rr * 2, rr * 2);
        G::SolidBrush inti(wr((int)(255 * a), 255, 255, 255));
        gl->FillEllipse(&inti, b.x - 2.6f, b.y - 2.6f, 5.2f, 5.2f);
    }
}

void gambarLatar(float t) {
    // Lapisan aurora lembut pada skala 1/8, lalu diperbesar
    gk->Clear(wr(255, 5, 5, 5));
    gk2->Clear(wr(255, 5, 5, 5));
    for (int i = 0; i < 5; i++) {
        const Gumpalan &b = GUMPALAN[i];
        float x = (b.cx + b.ax * (float)sin(t * b.fx + i)) / 8.0f;
        float y = (b.cy + b.ay * (float)cos(t * b.fy + i * 2)) / 8.0f;
        cahaya(gk, x, y, b.r / 8.0f, b.kr, b.kh, b.kb, b.a);
        cahaya(gk2, x / 2.0f, y / 2.0f, b.r / 16.0f, b.kr, b.kh, b.kb, b.a);
    }
    skala(gl, kecil, LEBAR / 8, TINGGI / 8);
    if (cahayaAlfa > 0.01f) {
        cahaya(gl, cahayaX, cahayaY, 150.0f, 255, 255, 255, (int)(72 * cahayaAlfa), true);
        cahaya(gk2, cahayaX / 16.0f, cahayaY / 16.0f, 9.4f, 255, 255, 255, (int)(72 * cahayaAlfa), true);
    }

    // Dekorasi tajam (cincin dan titik) agar efek blur pada kaca terlihat
    G::Pen cincin(wr(42, 255, 255, 255), 1.5f);
    G::Pen cincinKecil(wr(40, 255, 255, 255), 1.0f);
    for (int i = 0; i < 3; i++) {
        float r = 110.0f + i * 75.0f;
        float x = 170.0f + i * 330.0f + 60.0f * (float)sin(t * 0.22f + i);
        float y = 330.0f + 120.0f * (float)cos(t * 0.17f + i * 2);
        gl->DrawEllipse(&cincin, x - r, y - r, r * 2, r * 2);
        gk2->DrawEllipse(&cincinKecil, (x - r) / 16.0f, (y - r) / 16.0f, r / 8.0f, r / 8.0f);
    }
    gambarBintang(t);

    // Versi buram untuk panel kaca
    skala(gb, kecil2, BW, BH);
}

void panel(int ix, int iy, int iw, int ih, float r) {
    float x = (float)ix, y = (float)iy, w = (float)iw, h = (float)ih;
    for (int k = 5; k >= 1; k--) {
        G::GraphicsPath bayang;
        jalur(bayang, x - k * 3, y - k * 3 + 10, w + k * 6, h + k * 6, r + k * 3);
        G::SolidBrush gelap(wr(9, 0, 0, 10));
        gl->FillPath(&gelap, &bayang);
    }
    G::GraphicsPath p;
    jalur(p, x, y, w, h, r);
    gl->SetClip(&p);
    gl->DrawImage(buram, 0, 0, LEBAR, TINGGI);
    G::LinearGradientBrush kaca(G::PointF(x, y), G::PointF(x, y + h), wr(62, 255, 255, 255), wr(14, 255, 255, 255));
    gl->FillPath(&kaca, &p);
    float fase = (float)fmod(tAnim * 0.1f + ix * 0.0021f + iy * 0.0017f, 1.0f);
    float pusat = x - 120.0f + (w + 240.0f) * fase;
    G::Color warnaKilau[3] = { wr(0, 255, 255, 255), wr(26, 255, 255, 255), wr(0, 255, 255, 255) };
    float posKilau[3] = { 0.0f, 0.5f, 1.0f };
    G::LinearGradientBrush kilauan(G::PointF(pusat - 110.0f, y), G::PointF(pusat + 110.0f, y), wr(0, 255, 255, 255), wr(0, 255, 255, 255));
    kilauan.SetInterpolationColors(warnaKilau, posKilau, 3);
    gl->FillRectangle(&kilauan, pusat - 110.0f, y, 220.0f, h);
    gl->ResetClip();
    G::LinearGradientBrush garis(G::PointF(x, y), G::PointF(x + w, y + h), wr(170, 255, 255, 255), wr(28, 255, 255, 255));
    G::Pen tepi(&garis, 1.4f);
    gl->DrawPath(&tepi, &p);
    G::Pen kilau(wr(70, 255, 255, 255), 1.0f);
    gl->DrawLine(&kilau, x + r, y + 2.0f, x + w - r, y + 2.0f);
}

void gambarTombol(const Tombol &b) {
    float s = b.sorot, a = b.pilih, ins = 2.0f * b.tekan;
    float x = b.x + ins, y = b.y + ins, w = b.w - ins * 2, h = b.h - ins * 2;
    G::GraphicsPath p;
    jalur(p, x, y, w, h, 14.0f);
    if (s > 0.02f) {
        G::Pen sinar(wr((int)(46 * s), 255, 255, 255), 6.0f);
        gl->DrawPath(&sinar, &p);
    }
    G::LinearGradientBrush kaca(G::PointF(x, y), G::PointF(x, y + h), wr((int)(46 + 44 * s), 255, 255, 255), wr((int)(12 + 30 * s), 255, 255, 255));
    gl->FillPath(&kaca, &p);
    if (s > 0.02f) {
        gl->SetClip(&p);
        cahaya(gl, mouseX, mouseY, 80.0f, 255, 255, 255, (int)(70 * s), true);
        gl->ResetClip();
    }
    if (a > 0.01f) {
        G::LinearGradientBrush aksen(G::PointF(x, y), G::PointF(x + w, y + h), wr((int)(245 * a), 255, 255, 255), wr((int)(245 * a), 185, 185, 185));
        gl->FillPath(&aksen, &p);
    }
    G::Pen tepi(wr((int)(110 + 120 * s), 255, 255, 255), 1.3f);
    gl->DrawPath(&tepi, &p);
    int abu = (int)(255 * (1.0f - a) + 8 * a);
    G::SolidBrush warnaTeks(wr(255, abu, abu, abu));
    gl->DrawString(lebar(b.nama).c_str(), -1, fTombol, G::RectF(x, y, w, h), fmtTengah, &warnaTeks);
}

int cariTombol(int mx, int my) {
    for (int i = 0; i < JUMLAH_TOMBOL; i++) {
        const Tombol &b = daftarTombol[i];
        if (mx >= b.x && mx < b.x + b.w && my >= b.y && my < b.y + b.h) return i;
    }
    return -1;
}

void pil(float &kanan, const string &s) {
    G::RectF kotak;
    wstring w = lebar(s);
    gl->MeasureString(w.c_str(), -1, fSub, G::PointF(0.0f, 0.0f), fmtKiri, &kotak);
    float lebarPil = kotak.Width + 28.0f, x = kanan - lebarPil, y = 34.0f, h = 28.0f;
    G::GraphicsPath p;
    jalur(p, x, y, lebarPil, h, 14.0f);
    G::SolidBrush isi(wr(30, 255, 255, 255));
    gl->FillPath(&isi, &p);
    G::Pen tepi(wr(85, 255, 255, 255), 1.0f);
    gl->DrawPath(&tepi, &p);
    tulis(s, fSub, x, y, lebarPil, h, fmtTengah, 235);
    kanan = x - 8.0f;
}

void render() {
    double now = detik();
    float t = (float)(now - waktuMulai);
    float dt = (float)(now - waktuLalu);
    if (dt > 0.05f) dt = 0.05f;
    waktuLalu = now;
    tAnim = t;
    float lembut = 1.0f - (float)exp(-dt * 9.0f);
    cahayaX += (mouseX - cahayaX) * lembut;
    cahayaY += (mouseY - cahayaY) * lembut;
    cahayaAlfa += ((kursorAda ? 1.0f : 0.0f) - cahayaAlfa) * (1.0f - (float)exp(-dt * 6.0f));

    gambarLatar(t);
    perbaruiRasi(dt);
    panel(16, 16, 1028, 64, 22);
    panel(16, 96, 300, 528, 24);
    panel(332, 96, 712, 150, 24);
    panel(332, 262, 712, 362, 24);

    tulis("Sistem Perpustakaan", fJudul, 36, 18, 500, 36, fmtKiri, 255);
    tulis("Pinjam, antre, cari, dan urutkan koleksi buku", fSub, 38, 54, 500, 20, fmtKiri, 185);
    float kananPil = 1028.0f;
    pil(kananPil, angkaKeString(jumlahAntrian) + " antrian");
    pil(kananPil, angkaKeString(jumlahAnggota) + " anggota");
    pil(kananPil, angkaKeString(jumlahBuku) + " buku");

    const char *label[] = { "Kode buku", "Judul", "Penulis", "Tahun terbit",
                            "ID anggota (kosong = anggota baru)", "Nama anggota baru" };
    HWND fokus = GetFocus();
    int fokusBaru = -1;
    for (int i = 0; i < JUMLAH_ISIAN; i++) {
        if (fokus == isian[i]) fokusBaru = i;
    }
    if (fokusBaru >= 0 && fokusBaru != fokusLama) denyut[fokusBaru] = 1.0f;
    fokusLama = fokusBaru;
    float langkahFokus = 1.0f - (float)exp(-dt * 12.0f);
    for (int i = 0; i < JUMLAH_ISIAN; i++) {
        fokusAnim[i] += ((i == fokusBaru ? 1.0f : 0.0f) - fokusAnim[i]) * langkahFokus;
        float f = fokusAnim[i];
        float x = 30.0f, y = 130.0f + i * 52, w = 272.0f, h = 30.0f;
        tulis(label[i], fLabel, 32, 110 + i * 52, 270, 18, fmtKiri, 200 + (int)(55 * f));
        for (int k = 3; k >= 1; k--) {
            G::GraphicsPath halo;
            jalur(halo, x - k * 2.0f * f, y - k * 2.0f * f, w + k * 4.0f * f, h + k * 4.0f * f, 10.0f + k * 2.0f * f);
            G::Pen penHalo(wr((int)(26 * f), 255, 255, 255), 2.0f);
            gl->DrawPath(&penHalo, &halo);
        }
        G::GraphicsPath sumur;
        jalur(sumur, x, y, w, h, 10.0f);
        G::SolidBrush isi(wr(255, 16, 16, 16));
        gl->FillPath(&isi, &sumur);
        G::Pen tepi(wr((int)(80 + 175 * f), 255, 255, 255), 1.2f + 0.7f * f);
        gl->DrawPath(&tepi, &sumur);
        if (denyut[i] > 0.0f) {
            denyut[i] -= dt / 0.55f;
            if (denyut[i] < 0.0f) denyut[i] = 0.0f;
            float prog = 1.0f - denyut[i];
            float e = 14.0f * (1.0f - (1.0f - prog) * (1.0f - prog) * (1.0f - prog));
            G::GraphicsPath gelombang;
            jalur(gelombang, x - e, y - e, w + e * 2, h + e * 2, 10.0f + e);
            G::Pen penGel(wr((int)(150 * denyut[i]), 255, 255, 255), 1.5f);
            gl->DrawPath(&penGel, &gelombang);
        }
    }
    tulis("Urutkan berdasarkan", fLabel, 32, 430, 270, 18, fmtKiri, 225);
    tulis("Algoritma", fLabel, 32, 484, 270, 18, fmtKiri, 225);

    // Kotak hasil (kaca gelap) dengan teks digambar sendiri agar partikel tetap terlihat
    G::GraphicsPath sumurHasil;
    jalur(sumurHasil, 346.0f, 276.0f, 684.0f, 334.0f, 16.0f);
    G::SolidBrush gelap(wr(150, 0, 0, 0));
    gl->FillPath(&gelap, &sumurHasil);
    float kilat = 0.0f;
    if (riak < 1.0f) {
        riak += dt / 0.8f;
        if (riak > 1.0f) riak = 1.0f;
        float ease = 1.0f - (1.0f - riak) * (1.0f - riak) * (1.0f - riak);
        kilat = 1.0f - riak;
        G::SolidBrush gel(wr((int)(46 * kilat), 255, 255, 255));
        gl->SetClip(&sumurHasil);
        gl->FillEllipse(&gel, riakX - 520.0f * ease, riakY - 520.0f * ease, 1040.0f * ease, 1040.0f * ease);
        gl->ResetClip();
    }
    G::Pen tepiHasil(wr((int)(55 + 150 * kilat), 255, 255, 255), 1.2f + 0.6f * kilat);
    gl->DrawPath(&tepiHasil, &sumurHasil);
    int n = (int)baris.size();
    int maks = n > BARIS_TAMPIL ? n - BARIS_TAMPIL : 0;
    if (gulung > maks) gulung = maks;
    if (gulung < 0) gulung = 0;
    gulungF += (gulung - gulungF) * (1.0f - (float)exp(-dt * 14.0f));
    if (fabs(gulung - gulungF) < 0.002f) gulungF = (float)gulung;
    masuk += dt / 0.45f;
    if (masuk > 1.0f) masuk = 1.0f;
    float em = 1.0f - (1.0f - masuk) * (1.0f - masuk) * (1.0f - masuk);
    int awal = (int)floor(gulungF);
    float pecah = gulungF - awal;
    gl->SetClip(&sumurHasil);
    for (int i = 0; i <= BARIS_TAMPIL && awal + i < n; i++) {
        tulis(baris[awal + i], fMono, 358, 287.0f + (i - pecah) * 15.5f + (1.0f - em) * 10.0f, 660, 16, fmtKiri, (int)(235 * em));
    }
    gl->ResetClip();
    if (maks > 0) {
        float tinggiThumb = 318.0f * BARIS_TAMPIL / n;
        if (tinggiThumb < 24.0f) tinggiThumb = 24.0f;
        float yThumb = 284.0f + (318.0f - tinggiThumb) * gulungF / maks;
        G::GraphicsPath thumb;
        jalur(thumb, 1018.0f, yThumb, 5.0f, tinggiThumb, 2.5f);
        G::SolidBrush warnaThumb(wr(110, 255, 255, 255));
        gl->FillPath(&warnaThumb, &thumb);
    }

    for (int i = 0; i < JUMLAH_TOMBOL; i++) {
        Tombol &b = daftarTombol[i];
        b.sorot += (((i == hoverIdx || i == tekanIdx) ? 1.0f : 0.0f) - b.sorot) * (1.0f - (float)exp(-dt * 14.0f));
        b.tekan += (((i == tekanIdx) ? 1.0f : 0.0f) - b.tekan) * (1.0f - (float)exp(-dt * 22.0f));
        bool aksen = b.id == BTN_URUT || b.id == CHIP_KRITERIA + kriteriaPilih || b.id == CHIP_ALGO + algoPilih;
        b.pilih += ((aksen ? 1.0f : 0.0f) - b.pilih) * (1.0f - (float)exp(-dt * 10.0f));
        gambarTombol(b);
    }
    gambarRasi();
}

void tampilkan(HDC dc) {
    G::Graphics gw(dc);
    gw.SetCompositingMode(G::CompositingModeSourceCopy);
    gw.SetInterpolationMode(G::InterpolationModeNearestNeighbor);
    gw.SetPixelOffsetMode(G::PixelOffsetModeHalf);
    gw.DrawImage(latar, 0, 0, LEBAR, TINGGI);
}

void segarkan() {
    render();
    HDC dc = GetDC(jendela);
    tampilkan(dc);
    ReleaseDC(jendela, dc);
}

// ---------- Logika form ----------
string ambil(int i) {
    char s[256];
    GetWindowTextA(isian[i], s, 256);
    return pangkas(s);
}

// Mengembalikan -1 jika bukan angka
int angka(const string &s) {
    if (s.empty() || s.length() > 6 || s.find_first_not_of("0123456789") != string::npos) {
        return -1;
    }
    return atoi(s.c_str());
}

string pas(const string &s, int lebarKolom) {
    if ((int)s.length() >= lebarKolom) {
        return s.substr(0, lebarKolom - 3) + ".. ";
    }
    return rataKiri(s, lebarKolom);
}

string tabel(Buku a[], int n) {
    string h = pas("Kode", 7) + pas("Judul", 44) + pas("Penulis", 21) + pas("Tahun", 6)
             + pas("Status", 10) + "Pinjam\n" + string(94, '-') + "\n";
    for (int i = 0; i < n; i++) {
        h += pas(a[i].kode, 7) + pas(a[i].judul, 44) + pas(a[i].penulis, 21)
           + pas(angkaKeString(a[i].tahun), 6) + pas(a[i].dipinjam ? "Dipinjam" : "Tersedia", 10)
           + angkaKeString(a[i].jumlahPinjam) + "x\n";
    }
    return h;
}

void tulisHasil(const string &s) {
    baris.clear();
    string b;
    for (size_t i = 0; i <= s.length(); i++) {
        if (i == s.length() || s[i] == '\n') {
            while (b.length() > 98) {
                baris.push_back(b.substr(0, 98));
                b = "  " + b.substr(98);
            }
            baris.push_back(b);
            b = "";
        } else if (s[i] != '\r') {
            b += s[i];
        }
    }
    if (!baris.empty() && baris.back().empty()) baris.pop_back();
    gulung = 0;
    gulungF = 0;
    masuk = 0;
}

void tambahDariForm() {
    string kode = hurufBesar(ambil(E_KODE)), judul = ambil(E_JUDUL), penulis = ambil(E_PENULIS);
    int tahun = angka(ambil(E_TAHUN));
    long long langkah = 0;
    if (kode.empty() || kode.find(' ') != string::npos || judul.empty() || penulis.empty()) {
        cout << "Isi kode (tanpa spasi), judul, dan penulis.\n";
    } else if (tahun < 1000 || tahun > 2026) {
        cout << "Tahun terbit harus antara 1000 dan 2026.\n";
    } else if (cariLinearKode(buku, jumlahBuku, kode, langkah) != -1) {
        cout << "Kode buku sudah digunakan.\n";
    } else if (tambahBuku(kode, judul, penulis, tahun)) {
        cout << "Buku berhasil ditambahkan.\n\n" << tabel(buku, jumlahBuku);
    } else {
        cout << "Penyimpanan buku penuh.\n";
    }
}

void pinjamDariForm() {
    string kode = hurufBesar(ambil(E_KODE)), teksId = ambil(E_ID), nama = ambil(E_NAMA);
    long long langkah = 0;
    if (cariLinearKode(buku, jumlahBuku, kode, langkah) == -1) {
        cout << "Isi kode buku yang valid, misalnya B001.\n";
        return;
    }
    int id = teksId.empty() ? 0 : angka(teksId);
    if (id == 0) {
        if (nama.empty()) {
            cout << "Isi ID anggota, atau nama untuk mendaftarkan anggota baru.\n";
            return;
        }
        id = tambahAnggota(nama);
        if (id == 0) {
            cout << "Data anggota penuh.\n";
            return;
        }
        cout << "Anggota baru dibuat dengan ID: " << id << "\n";
        SetWindowTextA(isian[E_ID], angkaKeString(id).c_str());
        SetWindowTextA(isian[E_NAMA], "");
    }
    prosesPinjam(id, kode);
    cout << "\n" << tabel(buku, jumlahBuku);
}

void jalankan(int tombol) {
    if (tombol == 112) {
        tulisHasil("Menjalankan analisis performa, mohon tunggu beberapa detik...");
        segarkan();
    }
    ostringstream tangkap;
    streambuf *asli = cout.rdbuf(tangkap.rdbuf());
    string kode = hurufBesar(ambil(E_KODE));
    long long langkah = 0;
    switch (tombol) {
        case 101: tambahDariForm(); break;
        case 102: cout << tabel(buku, jumlahBuku); break;
        case 103: {
            if (!terurutKode(buku, jumlahBuku)) {
                urutkan(buku, jumlahBuku, ALGO_MERGE, KRITERIA_KODE);
                cout << "Data diurutkan dulu dengan Merge Sort.\n";
            }
            int i = cariBinaryKode(buku, jumlahBuku, kode, langkah);
            if (i == -1) cout << "Kode tidak ditemukan (" << langkah << " langkah).\n";
            else cout << "Ditemukan pada indeks " << i << " (" << langkah << " langkah).\n\n" << tabel(&buku[i], 1);
            break;
        }
        case 104: {
            int hasil[MAKS_BUKU];
            int n = cariLinearJudul(buku, jumlahBuku, ambil(E_JUDUL), hasil, langkah);
            cout << n << " buku ditemukan (" << langkah << " langkah).\n\n";
            for (int i = 0; i < n; i++) cout << tabel(&buku[hasil[i]], 1);
            break;
        }
        case 105: pinjamDariForm(); break;
        case 106:
            if (angka(ambil(E_ID)) < 1 || kode.empty()) cout << "Isi ID anggota dan kode buku.\n";
            else if (prosesKembali(angka(ambil(E_ID)), kode)) cout << "\n" << tabel(buku, jumlahBuku);
            break;
        case 107: tampilAntrian(); break;
        case 108: tampilRiwayat(); break;
        case 109: batalkanPinjamTerakhir(); break;
        case 110: {
            static Buku top[MAKS_BUKU];
            int n = 0;
            for (int i = 0; i < jumlahBuku; i++) {
                if (buku[i].jumlahPinjam > 0) top[n++] = buku[i];
            }
            selectionSort(top, n, KRITERIA_POPULER);
            if (n == 0) cout << "Belum ada buku yang pernah dipinjam.\n";
            else cout << "Buku terpopuler\n\n" << tabel(top, n < 5 ? n : 5);
            break;
        }
        case 111: tampilAnggota(); break;
        case 112: analisisPerforma(); break;
        case BTN_URUT: {
            int kriteria = kriteriaPilih + 1, algo = algoPilih + 1;
            jumlahBanding = 0;
            urutkan(buku, jumlahBuku, algo, kriteria);
            cout << "Diurutkan berdasarkan " << namaKriteria(kriteria) << " dengan " << namaAlgoritma(algo)
                 << " (" << jumlahBanding << " perbandingan).\n\n" << tabel(buku, jumlahBuku);
            break;
        }
    }
    cout.rdbuf(asli);
    tulisHasil(tangkap.str());
}

void aksi(int id) {
    if (id >= CHIP_KRITERIA && id < CHIP_KRITERIA + 3) {
        kriteriaPilih = id - CHIP_KRITERIA;
    } else if (id >= CHIP_ALGO && id < CHIP_ALGO + 4) {
        algoPilih = id - CHIP_ALGO;
    } else {
        jalankan(id);
    }
}

// ---------- Pembuatan jendela ----------
wstring namaHuruf;

// Pakai font pertama yang terpasang: OpenAI Sans, lalu Inter (pengganti terdekat), lalu Segoe UI
wstring pilihHuruf() {
    const wchar_t *kandidat[] = { L"OpenAI Sans", L"Inter", L"Segoe UI", L"Arial" };
    for (int i = 0; i < 4; i++) {
        G::FontFamily keluarga(kandidat[i]);
        if (keluarga.IsAvailable()) return kandidat[i];
    }
    return L"Arial";
}

G::Font *huruf(const wchar_t *nama, const wchar_t *cadangan, float ukuran, int gaya) {
    G::Font *f = new G::Font(nama, ukuran, gaya, G::UnitPixel);
    if (!f->IsAvailable()) {
        delete f;
        f = new G::Font(cadangan, ukuran, gaya, G::UnitPixel);
    }
    return f;
}

void buatGrafik() {
    latar = new G::Bitmap(LEBAR, TINGGI, PixelFormat32bppPARGB);
    kecil = new G::Bitmap(LEBAR / 8, TINGGI / 8, PixelFormat32bppPARGB);
    kecil2 = new G::Bitmap(BW, BH, PixelFormat32bppPARGB);
    buram = new G::Bitmap(LEBAR, TINGGI, PixelFormat32bppPARGB);
    gl = new G::Graphics(latar);
    gk = new G::Graphics(kecil);
    gk2 = new G::Graphics(kecil2);
    gb = new G::Graphics(buram);
    gl->SetSmoothingMode(G::SmoothingModeAntiAlias);
    gl->SetTextRenderingHint(G::TextRenderingHintAntiAlias);
    gl->SetInterpolationMode(G::InterpolationModeHighQualityBilinear);
    gk->SetSmoothingMode(G::SmoothingModeAntiAlias);
    gk2->SetSmoothingMode(G::SmoothingModeAntiAlias);
    gb->SetInterpolationMode(G::InterpolationModeHighQualityBilinear);
    gk2->SetInterpolationMode(G::InterpolationModeHighQualityBicubic);

    fJudul = huruf(namaHuruf.c_str(), L"Arial", 28.0f, G::FontStyleRegular);
    fSub = huruf(namaHuruf.c_str(), L"Arial", 13.0f, G::FontStyleRegular);
    fLabel = huruf(namaHuruf.c_str(), L"Arial", 12.0f, G::FontStyleRegular);
    fTombol = huruf(namaHuruf.c_str(), L"Arial", 13.0f, G::FontStyleBold);
    fMono = huruf(L"Consolas", L"Courier New", 12.0f, G::FontStyleRegular);
    fmtKiri = new G::StringFormat(G::StringFormat::GenericTypographic());
    fmtTengah = new G::StringFormat(G::StringFormat::GenericTypographic());
    fmtTengah->SetAlignment(G::StringAlignmentCenter);
    fmtTengah->SetLineAlignment(G::StringAlignmentCenter);
    fmtKanan = new G::StringFormat(G::StringFormat::GenericTypographic());
    fmtKanan->SetAlignment(G::StringAlignmentFar);
    buatBintang();
}

void buatKontrol(HWND hwnd) {
    for (int i = 0; i < JUMLAH_ISIAN; i++) {
        isian[i] = CreateWindowExA(0, "EDIT", "", WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL,
                                   42, 135 + i * 52, 248, 20, hwnd, NULL, GetModuleHandle(NULL), NULL);
        SendMessageA(isian[i], WM_SETFONT, (WPARAM)fontUI, TRUE);
        SendMessageA(isian[i], EM_SETLIMITTEXT, 100, 0);
    }
}

void isiTombol(int i, int x, int y, int w, int h, int id, const string &nama) {
    Tombol &b = daftarTombol[i];
    b.x = x; b.y = y; b.w = w; b.h = h; b.id = id; b.nama = nama; b.sorot = 0; b.tekan = 0; b.pilih = 0;
}

void buatTombol() {
    const char *nama[] = { "Tambah buku", "Semua buku", "Cari kode", "Cari judul",
                           "Pinjam", "Kembalikan", "Antrian", "Riwayat",
                           "Undo pinjam", "Terpopuler", "Daftar anggota", "Analisis performa" };
    for (int i = 0; i < 12; i++) {
        isiTombol(i, 344 + (i % 4) * 174, 108 + (i / 4) * 44, 166, 38, BTN_AWAL + i, nama[i]);
    }
    isiTombol(12, 30, 574, 272, 36, BTN_URUT, "Urutkan buku");
    const char *kriteria[] = { "Kode", "Judul", "Tahun" };
    for (int i = 0; i < 3; i++) isiTombol(13 + i, 30 + i * 93, 450, 86, 26, CHIP_KRITERIA + i, kriteria[i]);
    for (int i = 0; i < 4; i++) {
        string a = namaAlgoritma(i + 1);
        isiTombol(16 + i, 30 + (i % 2) * 139, 504 + (i / 2) * 30, 133, 26, CHIP_ALGO + i, a);
    }
}

LRESULT CALLBACK prosedur(HWND hwnd, UINT pesan, WPARAM wp, LPARAM lp) {
    switch (pesan) {
        case WM_CREATE:
            jendela = hwnd;
            buatGrafik();
            buatKontrol(hwnd);
            buatTombol();
            tulisHasil("Selamat datang. Berikut koleksi saat ini.\n\n" + tabel(buku, jumlahBuku));
            waktuMulai = waktuLalu = detik();
            segarkan();
            return 0;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC dc = BeginPaint(hwnd, &ps);
            tampilkan(dc);
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_ERASEBKGND:
            return 1;
        case WM_CTLCOLOREDIT:
            SetTextColor((HDC)wp, RGB(255, 255, 255));
            SetBkColor((HDC)wp, RGB(16, 16, 16));
            return (LRESULT)kuasIsian;
        case WM_SETCURSOR:
            if (hoverIdx >= 0 && LOWORD(lp) == HTCLIENT) {
                SetCursor(LoadCursorA(NULL, MAKEINTRESOURCEA(32649)));
                return TRUE;
            }
            break;
        case WM_MOUSEMOVE: {
            int mx = (short)LOWORD(lp), my = (short)HIWORD(lp);
            if (!melacak) {
                TRACKMOUSEEVENT te;
                te.cbSize = sizeof(te);
                te.dwFlags = TME_LEAVE;
                te.hwndTrack = hwnd;
                te.dwHoverTime = 0;
                TrackMouseEvent(&te);
                melacak = true;
            }
            if (!kursorAda) {
                cahayaX = (float)mx;
                cahayaY = (float)my;
            }
            mouseX = (float)mx;
            mouseY = (float)my;
            kursorAda = true;
            hoverIdx = cariTombol(mx, my);
            return 0;
        }
        case WM_MOUSELEAVE:
            melacak = false;
            kursorAda = false;
            hoverIdx = -1;
            return 0;
        case WM_LBUTTONDOWN: {
            int mx = (short)LOWORD(lp), my = (short)HIWORD(lp);
            tekanIdx = cariTombol(mx, my);
            int sumurIsi = -1;
            for (int i = 0; i < JUMLAH_ISIAN; i++) {
                if (mx >= 30 && mx < 302 && my >= 130 + i * 52 && my < 160 + i * 52) sumurIsi = i;
            }
            SetFocus(sumurIsi >= 0 ? isian[sumurIsi] : hwnd);
            if (mx >= 346 && mx < 1030 && my >= 276 && my < 610) {
                riak = 0.0f;
                riakX = (float)mx;
                riakY = (float)my;
            }
            if (tekanIdx >= 0) SetCapture(hwnd);
            return 0;
        }
        case WM_LBUTTONUP: {
            if (tekanIdx >= 0) {
                ReleaseCapture();
                int mx = (short)LOWORD(lp), my = (short)HIWORD(lp);
                int id = daftarTombol[tekanIdx].id;
                bool sama = cariTombol(mx, my) == tekanIdx;
                tekanIdx = -1;
                if (sama) {
                    HCURSOR lama = SetCursor(LoadCursorA(NULL, IDC_WAIT));
                    aksi(id);
                    SetCursor(lama);
                }
            }
            return 0;
        }
        case WM_MOUSEWHEEL:
            gulung -= ((short)HIWORD(wp)) / 120 * 3;
            return 0;
        case WM_DESTROY:
            delete gl; delete gk; delete gk2; delete gb;
            delete latar; delete kecil; delete kecil2; delete buram;
            delete fJudul; delete fSub; delete fLabel; delete fTombol; delete fMono;
            delete fmtKiri; delete fmtTengah; delete fmtKanan;
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcA(hwnd, pesan, wp, lp);
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE, LPSTR, int tampil) {
    G::GdiplusStartupInput masukan;
    ULONG_PTR token;
    G::GdiplusStartup(&token, &masukan, NULL);
    // Timer Windows dibuat presisi 1 ms agar animasi tidak patah-patah
    typedef UINT (WINAPI *FungsiPeriode)(UINT);
    HMODULE winmm = LoadLibraryA("winmm.dll");
    FungsiPeriode mulaiPeriode = winmm ? (FungsiPeriode)GetProcAddress(winmm, "timeBeginPeriod") : NULL;
    if (mulaiPeriode) mulaiPeriode(1);
    isiDataContoh();

    kuasIsian = CreateSolidBrush(RGB(16, 16, 16));
    namaHuruf = pilihHuruf();
    string namaHurufA(namaHuruf.begin(), namaHuruf.end());
    fontUI = CreateFontA(-14, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, namaHurufA.c_str());

    WNDCLASSA wc = WNDCLASSA();
    wc.lpfnWndProc = prosedur;
    wc.hInstance = hInst;
    wc.hCursor = LoadCursorA(NULL, IDC_ARROW);
    wc.lpszClassName = "PerpusKaca";
    RegisterClassA(&wc);

    DWORD gaya = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | WS_CLIPCHILDREN;
    RECT r = { 0, 0, LEBAR, TINGGI };
    AdjustWindowRect(&r, gaya, FALSE);
    HWND hwnd = CreateWindowExA(0, "PerpusKaca", "Sistem Perpustakaan", gaya, CW_USEDEFAULT, CW_USEDEFAULT,
                                r.right - r.left, r.bottom - r.top, NULL, NULL, hInst, NULL);
    ShowWindow(hwnd, tampil);

    MSG msg;
    bool jalan = true;
    while (jalan) {
        while (PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                jalan = false;
                break;
            }
            if ((msg.message == WM_KEYDOWN || msg.message == WM_CHAR) && msg.wParam == VK_RETURN) continue;
            if (msg.message == WM_MOUSEWHEEL) msg.hwnd = hwnd;
            if (!IsDialogMessageA(hwnd, &msg)) {
                TranslateMessage(&msg);
                DispatchMessageA(&msg);
            }
        }
        if (!jalan) break;
        if (IsIconic(hwnd)) {
            Sleep(30);
        } else if (detik() - waktuLalu >= 0.0155) {
            segarkan();
        } else {
            Sleep(1);
        }
    }
    G::GdiplusShutdown(token);
    return 0;
}
