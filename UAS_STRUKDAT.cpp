#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <stack>
#include <queue>
#include <cctype>
using namespace std;

// 1. KONSTANTA & STRUKTUR DATA GLOBAL
const int JUMLAH_TITIK = 10;       // Titik 0 (Bandara/Terminal Pusat) s.d. Titik 9
const int TARIF_PER_KM = 3500;     // Tarif transportasi Rp 3.500/km
const int INF = 1000000000;        // Nilai tak hingga untuk Shortest Path

// Struktur data paket wisata
struct PaketWisata {
    int id;
    string nama;
    string kategori;
    int harga;
};

// Struktur data riwayat booking (Digunakan Anggota 3)
struct Booking {
    string idBooking;
    string namaPemesan;
    vector<PaketWisata> daftarPaket;
    int totalHarga;
    bool terisi = false; // Penanda slot untuk Hash Table
};

// Struktur data sisi graf berbobot (Digunakan Anggota 4 & 5 - Kruskal/Bellman-Ford)
struct Edge {
    int src;
    int dest;
    int weight;
};

// 2. INISIALISASI VARIABEL GLOBAL DATASET

vector<PaketWisata> daftarPaket;                  // Master data 20 paket wisata
vector<PaketWisata> keranjangItinerary;           // Keranjang aktif (Fitur 4)

// Tiga representasi graf untuk BFS/DFS & Dijkstra/Kruskal
vector<pair<int, int>> adjList[JUMLAH_TITIK];     // {tujuan, jarak_km}
int adjMatrix[JUMLAH_TITIK][JUMLAH_TITIK];        // Matriks ketetanggaan berbobot
vector<Edge> daftarEdge;                          // Daftar semua edge tidak berarah

// Nama lokasi setiap titik wisata (0 - 9)
string namaTitik[JUMLAH_TITIK] = {
    "Bandara / Terminal Pusat (Titik 0)",
    "Kawasan Wisata Alam Utara (Titik 1)",
    "Pusat Kuliner Kota (Titik 2)",
    "Cagar Budaya & Museum (Titik 3)",
    "Taman Hiburan Terpadu (Titik 4)",
    "Danau & Bukit Panorama (Titik 5)",
    "Pasar Seni & Kerajinan (Titik 6)",
    "Desa Adat Tradisional (Titik 7)",
    "Pantai & Pelabuhan Wisata (Titik 8)",
    "Resor Pegunungan (Titik 9)"
};

// 3. FUNGSI HELPER UI TERMINAL & VALIDASI INPUT 
string padKanan(string teks, int lebar) {
    if ((int)teks.length() < lebar) {
        teks += string(lebar - teks.length(), ' ');
    }
    return teks;
}

string padKiri(string teks, int lebar) {
    if ((int)teks.length() < lebar) {
        teks = string(lebar - teks.length(), ' ') + teks;
    }
    return teks;
}

// Format angka menjadi tampilan Rupiah
string formatRupiah(int angka) {
    string s = to_string(angka);
    int n = (int)s.length() - 3;
    while (n > 0) {
        s.insert(n, ".");
        n -= 3;
    }
    return "Rp " + s;
}

// Validasi input bilangan bulat tanpa <limits>
int inputInt(const string& prompt, int minVal, int maxVal) {
    int nilai;
    while (true) {
        cout << prompt;
        if (cin >> nilai && nilai >= minVal && nilai <= maxVal) {
            cin.ignore(10000, '\n');
            return nilai;
        }
        cout << "[!] Input tidak valid. Masukkan angka antara "
             << minVal << " sampai " << maxVal << ".\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
}

void jedaLayar() {
    cout << "\nTekan ENTER untuk kembali ke menu...";
    cin.get();
}

void cetakHeader(const string& judul) {
    cout << "\n================================================================================\n";
    cout << "  " << judul << "\n";
    cout << "================================================================================\n";
}

// Helper menampilkan daftar paket wisata dalam bentuk tabel rapi
void tampilkanTabelPaket(const vector<PaketWisata>& data) {
    if (data.empty()) {
        cout << "[!] Tidak ada data paket wisata untuk ditampilkan.\n";
        return;
    }

    cout << "+------+----------------------------------------+------------+-----------------+\n";
    cout << "| " << padKanan("ID", 4)
         << " | " << padKanan("Nama Paket Wisata", 38)
         << " | " << padKanan("Kategori", 10)
         << " | " << padKiri("Harga Tiket", 15) << " |\n";
    cout << "+------+----------------------------------------+------------+-----------------+\n";

    for (size_t i = 0; i < data.size(); i++) {
        cout << "| " << padKanan(to_string(data[i].id), 4)
             << " | " << padKanan(data[i].nama, 38)
             << " | " << padKanan(data[i].kategori, 10)
             << " | " << padKiri(formatRupiah(data[i].harga), 15) << " |\n";
    }
    cout << "+------+----------------------------------------+------------+-----------------+\n";
}

// 4. DATA SEEDER: 20 PAKET WISATA & GRAF TITIK 0-9 (TUGAS ANGGOTA 1)

void initDataPaket() {
    daftarPaket = {
        {201, "Trekking Air Terjun Sipiso-piso",      "Alam",    150000},
        {202, "Camping Bukit Holbung",                "Alam",    200000},
        {203, "Snorkeling Pulau Weh",                 "Alam",    350000},
        {204, "Sunrise Gunung Sibayak",               "Alam",    175000},
        {205, "Wisata Danau Toba & Samosir",          "Alam",    250000},
        {206, "Tur Kuliner Malam Merdeka Walk",       "Kuliner", 120000},
        {207, "Wisata Kopi Tradisional Sidikalang",   "Kuliner",  95000},
        {208, "Food Tour Durian & Seafood",           "Kuliner", 180000},
        {209, "Kelas Masak Masakan Tradisional",      "Kuliner", 220000},
        {210, "Jajanan Pasar Lama Heritage",          "Kuliner",  85000},
        {211, "Tur Istana Maimun & Masjid Raya",      "Sejarah",  75000},
        {212, "Kunjungan Museum Negeri",              "Sejarah",  50000},
        {213, "Wisata Rumah Tjong A Fie",             "Sejarah",  65000},
        {214, "Napak Tilas Desa Adat Huta Siallagan", "Sejarah", 110000},
        {215, "Eksplorasi Benteng & Gedung Tua",      "Sejarah",  90000},
        {216, "Tiket Terusan Mikie Funland",          "Hiburan", 135000},
        {217, "Wahana Air Waterpark",                 "Hiburan", 100000},
        {218, "Konser Musik & Festival Budaya",       "Hiburan", 275000},
        {219, "Taman Hiburan Malam & Bianglala",      "Hiburan",  80000},
        {220, "Wahana Outbound & Flying Fox",         "Hiburan", 160000}
    };
}

void tambahEdge(int u, int v, int jarakKm) {
    adjList[u].push_back({v, jarakKm});
    adjList[v].push_back({u, jarakKm});

    adjMatrix[u][v] = jarakKm;
    adjMatrix[v][u] = jarakKm;

    daftarEdge.push_back({u, v, jarakKm});
}

void initGrafWisata() {
    for (int i = 0; i < JUMLAH_TITIK; i++) {
        adjList[i].clear();
        for (int j = 0; j < JUMLAH_TITIK; j++) {
            adjMatrix[i][j] = (i == j) ? 0 : INF;
        }
    }
    daftarEdge.clear();

    // 16 sisi sesuai gambar graf
    tambahEdge(0, 1, 5);
    tambahEdge(0, 2, 3);
    tambahEdge(0, 4, 7);
    tambahEdge(1, 3, 4);
    tambahEdge(1, 5, 6);
    tambahEdge(2, 4, 2);
    tambahEdge(2, 6, 9);
    tambahEdge(3, 5, 3);
    tambahEdge(3, 7, 8);
    tambahEdge(4, 6, 5);
    tambahEdge(4, 8, 6);
    tambahEdge(5, 7, 4);
    tambahEdge(5, 9, 7);
    tambahEdge(6, 8, 3);
    tambahEdge(7, 9, 2);
    tambahEdge(8, 9, 5);
}

void tampilkanPetaJalur() {
    cetakHeader("DAFTAR TITIK WISATA & KONEKSI JALUR (GRAF)");
    for (int i = 0; i < JUMLAH_TITIK; i++) {
        cout << "Titik " << i << " [" << namaTitik[i] << "] terhubung ke:\n   -> ";
        for (size_t j = 0; j < adjList[i].size(); j++) {
            cout << "Titik " << adjList[i][j].first
                 << " (" << adjList[i][j].second << " km)";
            if (j + 1 < adjList[i].size()) cout << ", ";
        }
        cout << "\n";
    }
}

// Mengubah teks menjadi huruf kecil
string keHurufKecil(string teks) {
    transform(teks.begin(), teks.end(), teks.begin(),
        [](unsigned char c) {
            return static_cast<char>(tolower(c));
        });
    return teks;
}

// Menentukan urutan kategori
int urutanKategori(const string& kategori) {
    if (kategori == "Alam") return 1;
    if (kategori == "Kuliner") return 2;
    if (kategori == "Sejarah") return 3;
    if (kategori == "Hiburan") return 4;
    return 5;
}

// 5. PLACEHOLDER MODUL ANGGOTA 2 - 5 (SIAP DIISI MASING-MASING ANGGOTA)
void menuSortingPaket() {
    cetakHeader("FITUR 1: SORTING PAKET WISATA");

    cout << "1. Urutkan berdasarkan kategori\n";
    cout << "2. Harga termurah ke termahal\n";
    cout << "3. Harga termahal ke termurah\n";

    int pilihan = inputInt("Pilih metode sorting (1-3): ", 1, 3);

    // Menggunakan salinan agar data utama tidak berubah
    vector<PaketWisata> hasil = daftarPaket;

    if (pilihan == 1) {

        // Sorting berdasarkan kategori
        // Urutan: Alam, Kuliner, Sejarah, Hiburan
        stable_sort(hasil.begin(), hasil.end(),
            [](const PaketWisata& a, const PaketWisata& b) {

                if (urutanKategori(a.kategori) != urutanKategori(b.kategori))
                    return urutanKategori(a.kategori) < urutanKategori(b.kategori);

                if (a.harga != b.harga)
                    return a.harga < b.harga;

                return a.nama < b.nama;
            });

        cout << "\nHasil sorting berdasarkan kategori:\n";

    } else if (pilihan == 2) {

        // Sorting harga ascending
        stable_sort(hasil.begin(), hasil.end(),
            [](const PaketWisata& a, const PaketWisata& b) {
                if (a.harga != b.harga)
                    return a.harga < b.harga;

                return a.nama < b.nama;
            });

        cout << "\nHasil sorting harga termurah ke termahal:\n";

    } else {

        // Sorting harga descending
        stable_sort(hasil.begin(), hasil.end(),
            [](const PaketWisata& a, const PaketWisata& b) {
                if (a.harga != b.harga)
                    return a.harga > b.harga;

                return a.nama < b.nama;
            });

        cout << "\nHasil sorting harga termahal ke termurah:\n";
    }

    tampilkanTabelPaket(hasil);
}

// ---------- FITUR 2: HASH TABLE PAKET (Separate Chaining) ----------
const int UKURAN_HASH_PAKET = 23;
vector<PaketWisata> tabelHashPaket[UKURAN_HASH_PAKET];
bool hashPaketSiap = false;

int hashIdPaket(int id) {
    return id % UKURAN_HASH_PAKET;
}

// Membangun hash table dari master data (hanya sekali)
void bangunHashPaket() {
    if (hashPaketSiap) return;
    for (int i = 0; i < UKURAN_HASH_PAKET; i++) tabelHashPaket[i].clear();
    for (size_t i = 0; i < daftarPaket.size(); i++) {
        tabelHashPaket[hashIdPaket(daftarPaket[i].id)].push_back(daftarPaket[i]);
    }
    hashPaketSiap = true;
}

// Mencari paket berdasarkan ID, mengembalikan pointer (nullptr jika tidak ada)
const PaketWisata* cariPaketHash(int id, int& langkah) {
    langkah = 0;
    int idx = hashIdPaket(id);
    for (size_t i = 0; i < tabelHashPaket[idx].size(); i++) {
        langkah++;
        if (tabelHashPaket[idx][i].id == id) return &tabelHashPaket[idx][i];
    }
    return nullptr;
}

void menuCariPaketHash() {
    cetakHeader("FITUR 2: CARI DETAIL PAKET BY ID (HASH TABLE)");
    bangunHashPaket();

    int idCari = inputInt("Masukkan ID Paket Wisata (201 - 220): ", 201, 220);

    int langkah = 0;
    const PaketWisata* hasil = cariPaketHash(idCari, langkah);

    cout << "\nFungsi hash : ID % " << UKURAN_HASH_PAKET << " = " << hashIdPaket(idCari)
         << "  (bucket ke-" << hashIdPaket(idCari) << ")\n";
    cout << "Jumlah pengecekan dalam bucket: " << langkah << "\n";

    if (hasil == nullptr) {
        cout << "\n[!] Paket dengan ID " << idCari << " tidak ditemukan.\n";
        return;
    }

    cout << "\nPaket ditemukan:\n";
    vector<PaketWisata> satu;
    satu.push_back(*hasil);
    tampilkanTabelPaket(satu);
}

// ---------- FITUR 4: KERANJANG (vector) & RIWAYAT BOOKING (Hash Table) ----------
const int UKURAN_HASH_BOOKING = 31;
Booking tabelBooking[UKURAN_HASH_BOOKING];   // Open addressing (linear probing)
int jumlahBooking = 0;
int counterBooking = 0;

int hashIdBooking(const string& id) {
    unsigned long h = 0;
    for (size_t i = 0; i < id.length(); i++) {
        h = h * 31 + (unsigned char)id[i];
    }
    return (int)(h % UKURAN_HASH_BOOKING);
}

// Menyimpan booking ke hash table, return false jika tabel penuh
bool simpanBooking(const Booking& b) {
    if (jumlahBooking >= UKURAN_HASH_BOOKING) return false;
    int idx = hashIdBooking(b.idBooking);
    while (tabelBooking[idx].terisi) {
        idx = (idx + 1) % UKURAN_HASH_BOOKING;   // linear probing
    }
    tabelBooking[idx] = b;
    tabelBooking[idx].terisi = true;
    jumlahBooking++;
    return true;
}

// Mencari booking berdasarkan ID Booking
Booking* cariBooking(const string& id) {
    int idx = hashIdBooking(id);
    for (int i = 0; i < UKURAN_HASH_BOOKING; i++) {
        if (!tabelBooking[idx].terisi) return nullptr;
        if (tabelBooking[idx].idBooking == id) return &tabelBooking[idx];
        idx = (idx + 1) % UKURAN_HASH_BOOKING;
    }
    return nullptr;
}

string buatIdBooking() {
    counterBooking++;
    string nomor = to_string(counterBooking);
    while (nomor.length() < 3) nomor = "0" + nomor;
    return "BK" + nomor;
}

int hitungTotalKeranjang() {
    int total = 0;
    for (size_t i = 0; i < keranjangItinerary.size(); i++) {
        total += keranjangItinerary[i].harga;
    }
    return total;
}

void tampilkanKeranjang() {
    cout << "\nIsi Keranjang Itinerary:\n";
    if (keranjangItinerary.empty()) {
        cout << "[!] Keranjang masih kosong.\n";
        return;
    }
    tampilkanTabelPaket(keranjangItinerary);
    cout << "Jumlah paket : " << keranjangItinerary.size() << "\n";
    cout << "Total harga  : " << formatRupiah(hitungTotalKeranjang()) << "\n";
}

void tampilkanDetailBooking(const Booking& b) {
    cout << "\n--------------------------------------------\n";
    cout << "ID Booking   : " << b.idBooking << "\n";
    cout << "Nama Pemesan : " << b.namaPemesan << "\n";
    cout << "Paket dipesan:\n";
    tampilkanTabelPaket(b.daftarPaket);
    cout << "Total Harga  : " << formatRupiah(b.totalHarga) << "\n";
    cout << "--------------------------------------------\n";
}

void tambahKeKeranjang() {
    bangunHashPaket();
    int id = inputInt("Masukkan ID Paket yang ingin ditambahkan (201 - 220): ", 201, 220);

    int langkah = 0;
    const PaketWisata* paket = cariPaketHash(id, langkah);
    if (paket == nullptr) {
        cout << "[!] Paket tidak ditemukan.\n";
        return;
    }

    for (size_t i = 0; i < keranjangItinerary.size(); i++) {
        if (keranjangItinerary[i].id == id) {
            cout << "[!] Paket \"" << paket->nama << "\" sudah ada di keranjang.\n";
            return;
        }
    }

    keranjangItinerary.push_back(*paket);
    cout << "[OK] Paket \"" << paket->nama << "\" berhasil ditambahkan ke keranjang.\n";
}

void hapusDariKeranjang() {
    if (keranjangItinerary.empty()) {
        cout << "[!] Keranjang masih kosong.\n";
        return;
    }
    tampilkanKeranjang();
    int id = inputInt("Masukkan ID Paket yang ingin dihapus (201 - 220): ", 201, 220);

    for (size_t i = 0; i < keranjangItinerary.size(); i++) {
        if (keranjangItinerary[i].id == id) {
            cout << "[OK] Paket \"" << keranjangItinerary[i].nama << "\" dihapus dari keranjang.\n";
            keranjangItinerary.erase(keranjangItinerary.begin() + i);
            return;
        }
    }
    cout << "[!] Paket dengan ID " << id << " tidak ada di keranjang.\n";
}

void checkoutKeranjang() {
    if (keranjangItinerary.empty()) {
        cout << "[!] Keranjang kosong. Tambahkan paket terlebih dahulu.\n";
        return;
    }
    if (jumlahBooking >= UKURAN_HASH_BOOKING) {
        cout << "[!] Riwayat booking penuh (maksimum " << UKURAN_HASH_BOOKING << " booking).\n";
        return;
    }

    tampilkanKeranjang();

    string nama;
    cout << "\nMasukkan nama pemesan: ";
    getline(cin, nama);
    if (nama.empty()) {
        cout << "[!] Nama pemesan tidak boleh kosong. Checkout dibatalkan.\n";
        return;
    }

    cout << "1. Konfirmasi pemesanan\n2. Batalkan\n";
    int konfirmasi = inputInt("Pilih (1-2): ", 1, 2);
    if (konfirmasi == 2) {
        cout << "[!] Checkout dibatalkan.\n";
        return;
    }

    Booking b;
    b.idBooking = buatIdBooking();
    b.namaPemesan = nama;
    b.daftarPaket = keranjangItinerary;
    b.totalHarga = hitungTotalKeranjang();

    simpanBooking(b);
    keranjangItinerary.clear();

    cout << "\n[OK] Pemesanan berhasil! Simpan ID Booking Anda.";
    tampilkanDetailBooking(b);
}

void cariRiwayatBooking() {
    if (jumlahBooking == 0) {
        cout << "[!] Belum ada riwayat booking.\n";
        return;
    }
    string id;
    cout << "Masukkan ID Booking (contoh: BK001): ";
    getline(cin, id);
    for (size_t i = 0; i < id.length(); i++) id[i] = (char)toupper((unsigned char)id[i]);

    Booking* hasil = cariBooking(id);
    if (hasil == nullptr) {
        cout << "[!] Booking dengan ID \"" << id << "\" tidak ditemukan.\n";
    } else {
        cout << "\n[OK] Booking ditemukan (slot hash ke-" << hashIdBooking(id) << ").";
        tampilkanDetailBooking(*hasil);
    }
}

void tampilkanSemuaRiwayat() {
    if (jumlahBooking == 0) {
        cout << "[!] Belum ada riwayat booking.\n";
        return;
    }
    cout << "\nDaftar Seluruh Riwayat Booking (" << jumlahBooking << " booking):\n";
    for (int i = 0; i < UKURAN_HASH_BOOKING; i++) {
        if (tabelBooking[i].terisi) {
            cout << "  [slot " << i << "] " << tabelBooking[i].idBooking
                 << " | " << padKanan(tabelBooking[i].namaPemesan, 20)
                 << " | " << tabelBooking[i].daftarPaket.size() << " paket"
                 << " | " << formatRupiah(tabelBooking[i].totalHarga) << "\n";
        }
    }
}

void menuManajemenBooking() {
    cetakHeader("FITUR 4: KERANJANG ITINERARY & RIWAYAT BOOKING");
    bangunHashPaket();

    int pilihan;
    do {
        cout << "\n  1. Lihat Keranjang\n";
        cout << "  2. Tambah Paket ke Keranjang\n";
        cout << "  3. Hapus Paket dari Keranjang\n";
        cout << "  4. Checkout / Konfirmasi Pemesanan\n";
        cout << "  5. Cari Riwayat Booking by ID Booking (Hash)\n";
        cout << "  6. Lihat Semua Riwayat Booking\n";
        cout << "  0. Kembali ke Menu Utama\n";
        pilihan = inputInt("Pilih (0-6): ", 0, 6);

        switch (pilihan) {
            case 1: tampilkanKeranjang(); break;
            case 2: tambahKeKeranjang(); break;
            case 3: hapusDariKeranjang(); break;
            case 4: checkoutKeranjang(); break;
            case 5: cariRiwayatBooking(); break;
            case 6: tampilkanSemuaRiwayat(); break;
            case 0: break;
        }
    } while (pilihan != 0);
}                                                                      

void menuSearchingPaket() {
    cetakHeader("FITUR 3: SEARCHING PAKET WISATA");
    cout << "1. Cari berdasarkan nama destinasi\n";
    cout << "2. Cari berdasarkan kisaran harga\n";

    int pilihan = inputInt("Pilih metode searching (1-2): ", 1, 2);

    vector<PaketWisata> hasil;

    if (pilihan == 1) {

        // LINEAR SEARCH BERDASARKAN NAMA
        string kataKunci;

        cout << "\nMasukkan nama atau kata kunci destinasi: ";
        getline(cin, kataKunci);

        if (kataKunci.empty()) {
            cout << "[!] Kata kunci tidak boleh kosong.\n";
            return;
        }

        string kunci = keHurufKecil(kataKunci);

        // Memeriksa setiap data paket satu per satu
        for (const PaketWisata& paket : daftarPaket) {

            if (keHurufKecil(paket.nama).find(kunci) != string::npos) {
                hasil.push_back(paket);
            }
        }

        cout << "\nHasil pencarian nama destinasi:\n";

    } else {

        // LINEAR SEARCH BERDASARKAN RENTANG HARGA
        int hargaMinimum = inputInt(
            "Masukkan harga minimum (Rp): ", 0, 1000000000
        );

        int hargaMaksimum = inputInt(
            "Masukkan harga maksimum (Rp): ",
            hargaMinimum, 1000000000
        );

        // Memeriksa harga setiap paket
        for (const PaketWisata& paket : daftarPaket) {

            if (paket.harga >= hargaMinimum &&
                paket.harga <= hargaMaksimum) {

                hasil.push_back(paket);
            }
        }

        cout << "\nHasil pencarian berdasarkan kisaran harga:\n";
    }

    if (hasil.empty()) {
        cout << "\n[!] Paket wisata tidak ditemukan.\n";
    } else {
        tampilkanTabelPaket(hasil);
    }
}



// ---------- FITUR 5: GRAF & TRAVERSAL WISATA (BFS & DFS) - ANGGOTA 4 ----------
void tampilkanMatriksGraf() {
    cout << "\nRepresentasi Adjacency Matrix (jarak dalam km, '-' = tidak terhubung):\n";
    cout << "     ";
    for (int j = 0; j < JUMLAH_TITIK; j++) {
        cout << padKiri("T" + to_string(j), 5);
    }
    cout << "\n    +" << string(JUMLAH_TITIK * 5, '-') << "\n";

    for (int i = 0; i < JUMLAH_TITIK; i++) {
        cout << padKiri("T" + to_string(i), 3) << " |";
        for (int j = 0; j < JUMLAH_TITIK; j++) {
            if (adjMatrix[i][j] == INF) {
                cout << padKiri("-", 5);
            } else {
                cout << padKiri(to_string(adjMatrix[i][j]), 5);
            }
        }
        cout << "\n";
    }
}

void tampilkanRepresentasiGraf() {
    cout << "\nRepresentasi Adjacency List (Titik 0 - 9):\n";
    for (int i = 0; i < JUMLAH_TITIK; i++) {
        cout << "  Titik " << i << " (" << padKanan(namaTitik[i], 38) << ") -> ";
        for (size_t j = 0; j < adjList[i].size(); j++) {
            cout << adjList[i][j].first << "(" << adjList[i][j].second << "km)";
            if (j + 1 < adjList[i].size()) cout << ", ";
        }
        cout << "\n";
    }
    tampilkanMatriksGraf();
}

void jalankanBFS(int titikAwal) {
    vector<bool> visited(JUMLAH_TITIK, false);
    vector<int> level(JUMLAH_TITIK, -1);
    vector<int> parent(JUMLAH_TITIK, -1);
    vector<int> urutan;
    queue<int> q;

    visited[titikAwal] = true;
    level[titikAwal] = 0;
    q.push(titikAwal);

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        urutan.push_back(u);

        for (size_t i = 0; i < adjList[u].size(); i++) {
            int v = adjList[u][i].first;
            if (!visited[v]) {
                visited[v] = true;
                level[v] = level[u] + 1;
                parent[v] = u;
                q.push(v);
            }
        }
    }

    cout << "\n[BFS - Breadth-First Search: Rekomendasi Lokasi Terdekat per Tahap]\n";
    cout << "Urutan kunjungan : ";
    for (size_t i = 0; i < urutan.size(); i++) {
        cout << "Titik " << urutan[i];
        if (i + 1 < urutan.size()) cout << " -> ";
    }
    cout << "\n\nRincian kunjungan per tahap (mulai dari " << namaTitik[titikAwal] << "):\n";
    cout << "+-------+-------+----------------------------------------+--------------------------+\n";
    cout << "| " << padKanan("Tahap", 5)
         << " | " << padKanan("Titik", 5)
         << " | " << padKanan("Nama Lokasi Wisata", 38)
         << " | " << padKanan("Akses Dari (Jarak)", 24) << " |\n";
    cout << "+-------+-------+----------------------------------------+--------------------------+\n";

    for (size_t i = 0; i < urutan.size(); i++) {
        int u = urutan[i];
        string akses = (parent[u] == -1)
            ? "Titik Awal"
            : "Titik " + to_string(parent[u]) + " (" + to_string(adjMatrix[parent[u]][u]) + " km)";

        cout << "| " << padKanan(to_string(level[u]), 5)
             << " | " << padKanan(to_string(u), 5)
             << " | " << padKanan(namaTitik[u], 38)
             << " | " << padKanan(akses, 24) << " |\n";
    }
    cout << "+-------+-------+----------------------------------------+--------------------------+\n";
}

void dfsRekursif(int u, vector<bool>& visited, vector<int>& urutan, vector<int>& parent) {
    visited[u] = true;
    urutan.push_back(u);

    for (size_t i = 0; i < adjList[u].size(); i++) {
        int v = adjList[u][i].first;
        if (!visited[v]) {
            parent[v] = u;
            dfsRekursif(v, visited, urutan, parent);
        }
    }
}

void jalankanDFS(int titikAwal) {
    vector<bool> visited(JUMLAH_TITIK, false);
    vector<int> parent(JUMLAH_TITIK, -1);
    vector<int> urutan;

    dfsRekursif(titikAwal, visited, urutan, parent);

    cout << "\n[DFS - Depth-First Search: Simulasi Eksplorasi Rute Mendalam]\n";
    cout << "Urutan kunjungan : ";
    for (size_t i = 0; i < urutan.size(); i++) {
        cout << "Titik " << urutan[i];
        if (i + 1 < urutan.size()) cout << " -> ";
    }
    cout << "\n\nRincian langkah eksplorasi (mulai dari " << namaTitik[titikAwal] << "):\n";
    cout << "+---------+-------+----------------------------------------+--------------------------+\n";
    cout << "| " << padKanan("Langkah", 7)
         << " | " << padKanan("Titik", 5)
         << " | " << padKanan("Nama Lokasi Wisata", 38)
         << " | " << padKanan("Akses Dari (Jarak)", 24) << " |\n";
    cout << "+---------+-------+----------------------------------------+--------------------------+\n";

    for (size_t i = 0; i < urutan.size(); i++) {
        int u = urutan[i];
        string akses = (parent[u] == -1)
            ? "Titik Awal"
            : "Titik " + to_string(parent[u]) + " (" + to_string(adjMatrix[parent[u]][u]) + " km)";

        cout << "| " << padKanan(to_string(i + 1), 7)
             << " | " << padKanan(to_string(u), 5)
             << " | " << padKanan(namaTitik[u], 38)
             << " | " << padKanan(akses, 24) << " |\n";
    }
    cout << "+---------+-------+----------------------------------------+--------------------------+\n";
}

void menuTraversalWisata() {
    cetakHeader("FITUR 5: SIMULASI URUTAN KUNJUNGAN WISATA (BFS & DFS)");
    cout << "Titik keberangkatan: " << namaTitik[0] << "\n\n";
    cout << "1. Simulasi BFS (Rekomendasi lokasi terdekat per tahap)\n";
    cout << "2. Simulasi DFS (Eksplorasi rute mendalam)\n";
    cout << "3. Tampilkan perbandingan BFS & DFS sekaligus\n";
    cout << "4. Lihat representasi graf (Adjacency List & Adjacency Matrix)\n";

    int pilihan = inputInt("Pilih simulasi (1-4): ", 1, 4);

    if (pilihan == 1) {
        jalankanBFS(0);
    } else if (pilihan == 2) {
        jalankanDFS(0);
    } else if (pilihan == 3) {
        jalankanBFS(0);
        jalankanDFS(0);
    } else {
        tampilkanRepresentasiGraf();
    }
}

void menuShortestPath() {
    cetakHeader("FITUR 6: RUTE TERPENDEK & BIAYA TRANSPORTASI (SHORTEST PATH)");
    int tujuan = inputInt("Masukkan Titik Wisata Tujuan (1 - 9): ", 1, 9);
    cout << "[TODO - Anggota 5] Hitung rute terpendek dari Titik 0 ke Titik " << tujuan << ".\n";
}

void menuShuttleMST() {
    cetakHeader("FITUR 7: JALUR SHUTTLE BUS MINIMUM (MINIMUM SPANNING TREE)");
    cout << "[TODO - Anggota 5] Hitung Minimum Spanning Tree untuk Titik 0 - 9.\n";
}


// 6. MAIN PROGRAM & NAVIGASI MENU CLI (TUGAS ANGGOTA 1)

int main() {
    initDataPaket();
    initGrafWisata();

    int pilihan;
    do {
        cetakHeader("APLIKASI SISTEM PARIWISATA & TRAVEL - NUSANTARA TOUR & TRAVEL");
        cout << "  1. Tampilkan Semua Daftar Paket Wisata (20 Paket)\n";
        cout << "  2. Urutkan Paket Wisata (Kategori & Harga)         [Fitur 1 - Sorting]\n";
        cout << "  3. Cari Detail Paket Berdasarkan ID Paket          [Fitur 2 - Hash]\n";
        cout << "  4. Cari Paket Berdasarkan Nama / Kisaran Harga     [Fitur 3 - Searching]\n";
        cout << "  5. Keranjang Itinerary & Riwayat Booking           [Fitur 4 - Array & Hash]\n";
        cout << "  6. Lihat Peta Koneksi Titik Wisata (Titik 0 - 9)\n";
        cout << "  7. Simulasi Urutan Kunjungan Wisata (BFS & DFS)    [Fitur 5 - Traversal]\n";
        cout << "  8. Hitung Rute Terpendek & Biaya Transportasi      [Fitur 6 - Shortest Path]\n";
        cout << "  9. Perencanaan Jalur Shuttle Bus Wisata (MST)      [Fitur 7 - MST]\n";
        cout << "  0. Keluar Aplikasi\n";
        cout << "--------------------------------------------------------------------------------\n";

        pilihan = inputInt("Pilih menu (0 - 9): ", 0, 9);

        switch (pilihan) {
            case 1:
                cetakHeader("DAFTAR SELURUH PAKET WISATA NUSANTARA TOUR & TRAVEL");
                tampilkanTabelPaket(daftarPaket);
                jedaLayar();
                break;
            case 2:
                menuSortingPaket();
                jedaLayar();
                break;
            case 3:
                menuCariPaketHash();
                jedaLayar();
                break;
            case 4:
                menuSearchingPaket();
                jedaLayar();
                break;
            case 5:
                menuManajemenBooking();
                jedaLayar();
                break;
            case 6:
                tampilkanPetaJalur();
                jedaLayar();
                break;
            case 7:
                menuTraversalWisata();
                jedaLayar();
                break;
            case 8:
                menuShortestPath();
                jedaLayar();
                break;
            case 9:
                menuShuttleMST();
                jedaLayar();
                break;
            case 0:
                cout << "\nTerima kasih telah menggunakan Nusantara Tour & Travel!\n";
                break;
        }
    } while (pilihan != 0);
return 0;
}
