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

int bacaInt(const string &pesan, int minimal, int maksimal) {
    int nilai;
    while (true) {
        cout << pesan;
        if (cin >> nilai) {
            cin.ignore(10000, '\n');
            if (nilai >= minimal && nilai <= maksimal) {
                return nilai;
            }
            cout << "Input harus antara " << minimal << " dan " << maksimal << ".\n";
        } else {
            if (cin.eof()) {
                return minimal;
            }
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Input tidak valid. Masukkan angka.\n";
        }
    }
}

string bacaTeks(const string &pesan) {
    string teks;
    while (true) {
        cout << pesan;
        if (!getline(cin, teks)) {
            return "";
        }
        teks = pangkas(teks);
        if (!teks.empty()) {
            return teks;
        }
        cout << "Input tidak boleh kosong.\n";
    }
}

string bacaKode(const string &pesan) {
    string kode;
    cout << pesan;
    if (cin >> kode) {
        cin.ignore(10000, '\n');
        return hurufBesar(kode);
    }
    return "";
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

void menuTambahBuku() {
    cout << "\n=== Tambah Buku Baru ===\n";
    if (jumlahBuku >= MAKS_BUKU) {
        cout << "Penyimpanan buku penuh (maksimal " << MAKS_BUKU << " buku).\n";
        return;
    }
    string kode = bacaKode("Masukkan kode buku (tanpa spasi): ");
    if (kode.empty()) {
        return;
    }
    long long langkah = 0;
    if (cariLinearKode(buku, jumlahBuku, kode, langkah) != -1) {
        cout << "Kode buku sudah digunakan. Penambahan dibatalkan.\n";
        return;
    }
    string judul = bacaTeks("Masukkan judul buku: ");
    if (judul.empty()) {
        return;
    }
    string penulis = bacaTeks("Masukkan nama penulis: ");
    if (penulis.empty()) {
        return;
    }
    int tahun = bacaInt("Masukkan tahun terbit (1000-2026): ", 1000, 2026);
    tambahBuku(kode, judul, penulis, tahun);
    cout << "Buku berhasil ditambahkan.\n";
}

void menuCariKode() {
    cout << "\n=== Cari Buku berdasarkan Kode (Binary Search) ===\n";
    if (jumlahBuku == 0) {
        cout << "Data buku masih kosong.\n";
        return;
    }
    string kode = bacaKode("Masukkan kode buku: ");
    if (kode.empty()) {
        return;
    }
    if (!terurutKode(buku, jumlahBuku)) {
        cout << "Data belum terurut berdasarkan kode, padahal binary search mensyaratkan data terurut.\n";
        cout << "Data diurutkan otomatis dengan Merge Sort berdasarkan kode...\n";
        urutkan(buku, jumlahBuku, ALGO_MERGE, KRITERIA_KODE);
    }
    long long langkah = 0;
    int indeks = cariBinaryKode(buku, jumlahBuku, kode, langkah);
    if (indeks != -1) {
        cout << "Buku ditemukan pada indeks ke-" << indeks << " (" << langkah << " langkah):\n";
        tampilBuku(buku[indeks]);
    } else {
        cout << "Buku dengan kode " << kode << " tidak ditemukan (" << langkah << " langkah).\n";
    }
}

void menuCariJudul() {
    cout << "\n=== Cari Buku berdasarkan Judul (Linear Search) ===\n";
    if (jumlahBuku == 0) {
        cout << "Data buku masih kosong.\n";
        return;
    }
    string judul = bacaTeks("Masukkan judul buku: ");
    if (judul.empty()) {
        return;
    }
    int hasil[MAKS_BUKU];
    long long langkah = 0;
    int jumlah = cariLinearJudul(buku, jumlahBuku, judul, hasil, langkah);
    if (jumlah == 0) {
        cout << "Buku dengan judul tersebut tidak ditemukan (" << langkah << " langkah).\n";
        return;
    }
    cout << jumlah << " buku ditemukan (" << langkah << " langkah):\n";
    for (int i = 0; i < jumlah; i++) {
        tampilBuku(buku[hasil[i]]);
    }
}

void menuUrutkan() {
    cout << "\n=== Urutkan Buku ===\n";
    if (jumlahBuku == 0) {
        cout << "Data buku masih kosong.\n";
        return;
    }
    cout << "Kriteria pengurutan:\n";
    cout << "1. Kode buku\n";
    cout << "2. Judul buku (A-Z)\n";
    cout << "3. Tahun terbit (terlama ke terbaru)\n";
    int kriteria = bacaInt("Pilih kriteria (1-3): ", 1, 3);
    cout << "Algoritma pengurutan:\n";
    cout << "1. Bubble Sort\n";
    cout << "2. Selection Sort\n";
    cout << "3. Merge Sort\n";
    cout << "4. Quick Sort\n";
    int algoritma = bacaInt("Pilih algoritma (1-4): ", 1, 4);
    jumlahBanding = 0;
    urutkan(buku, jumlahBuku, algoritma, kriteria);
    cout << "Buku diurutkan berdasarkan " << namaKriteria(kriteria) << " dengan "
         << namaAlgoritma(algoritma) << ".\n";
    cout << "Jumlah perbandingan: " << jumlahBanding << endl;
    tampilSemuaBuku();
}

void menuPinjam() {
    cout << "\n=== Pinjam Buku ===\n";
    int idAnggota = bacaInt("Masukkan ID anggota (0 untuk anggota baru): ", 0, 1000000);
    if (idAnggota == 0) {
        string nama = bacaTeks("Masukkan nama anggota: ");
        if (nama.empty()) {
            return;
        }
        idAnggota = tambahAnggota(nama);
        if (idAnggota == 0) {
            cout << "Data anggota penuh (maksimal " << MAKS_ANGGOTA << " anggota).\n";
            return;
        }
        cout << "Anggota baru dibuat dengan ID: " << idAnggota << endl;
    } else if (cariAnggota(idAnggota) == -1) {
        cout << "Anggota tidak ditemukan.\n";
        return;
    }
    string kode = bacaKode("Masukkan kode buku yang dipinjam: ");
    if (kode.empty()) {
        return;
    }
    prosesPinjam(idAnggota, kode);
}

void menuKembali() {
    cout << "\n=== Kembalikan Buku ===\n";
    int idAnggota = bacaInt("Masukkan ID anggota: ", 1, 1000000);
    string kode = bacaKode("Masukkan kode buku yang dikembalikan: ");
    if (kode.empty()) {
        return;
    }
    prosesKembali(idAnggota, kode);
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

void tampilMenu() {
    cout << "\n=========================================\n";
    cout << "   MINI PROJECT SISTEM PERPUSTAKAAN\n";
    cout << "=========================================\n";
    cout << "1.  Tambah Buku\n";
    cout << "2.  Tampilkan Semua Buku\n";
    cout << "3.  Cari Buku berdasarkan Kode (Binary Search)\n";
    cout << "4.  Cari Buku berdasarkan Judul (Linear Search)\n";
    cout << "5.  Urutkan Buku\n";
    cout << "6.  Pinjam Buku\n";
    cout << "7.  Kembalikan Buku\n";
    cout << "8.  Tampilkan Antrian Tunggu (Queue)\n";
    cout << "9.  Tampilkan Riwayat Peminjaman (Stack)\n";
    cout << "10. Batalkan Peminjaman Terakhir (Undo)\n";
    cout << "11. Tampilkan Buku Terpopuler\n";
    cout << "12. Tampilkan Daftar Anggota\n";
    cout << "13. Analisis Performa Sorting dan Searching\n";
    cout << "0.  Keluar\n";
    cout << "=========================================\n";
}

int main() {
    isiDataContoh();
    int pilihan;
    do {
        tampilMenu();
        pilihan = bacaInt("Pilih menu : ", 0, 13);
        switch (pilihan) {
            case 1:
                menuTambahBuku();
                break;
            case 2:
                tampilSemuaBuku();
                break;
            case 3:
                menuCariKode();
                break;
            case 4:
                menuCariJudul();
                break;
            case 5:
                menuUrutkan();
                break;
            case 6:
                menuPinjam();
                break;
            case 7:
                menuKembali();
                break;
            case 8:
                tampilAntrian();
                break;
            case 9:
                tampilRiwayat();
                break;
            case 10:
                batalkanPinjamTerakhir();
                break;
            case 11:
                tampilPopuler();
                break;
            case 12:
                tampilAnggota();
                break;
            case 13:
                analisisPerforma();
                break;
            case 0:
                cout << "Terima kasih telah menggunakan Sistem Perpustakaan.\n";
                break;
        }
    } while (pilihan != 0);
    return 0;
}
