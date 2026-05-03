#include <iostream>
#include <string>
#include <iomanip>
#include <algorithm>
#include <vector>
using namespace std;

const int MAX_KURSI      = 40;
const int MAX_RUTE       = 5;

// === Struct Section ===
struct Rute {
    int id;
    string kodeKereta, namaKereta, asal, tujuan, jamBerangkat, jamTiba;
    int durasi;
};

struct Kursi {
    int    nomor;
    string gerbong, kelas, pemesanNama;
    int    idRute;
    double harga;
    bool   tersedia;
};

struct Transaksi {
    int idTransaksi;
    int idRute;
    string namaPemesan;
    int jumlahKursi;
    int nomorKursi[10];
    double hargaSatuan[10];
    double totalHarga, bayar, kembalian;
};

struct Node {
    Transaksi data; // Isi datanya
    Node* next;     // Pointer untuk menunjuk ke gerbong selanjutnya
};

// === Data ===
Rute  daftarRute[MAX_RUTE];
Kursi daftarKursi[MAX_RUTE][MAX_KURSI];
Node* head = nullptr; 
Transaksi daftarTransaksi[100];
int jumlahTransaksi       = 0;
int idTransaksiBerikutnya = 2001;
int ruteAktif             = 0;

// === Inisialisasi Rute ===
void inisialisasiRute() {
    daftarRute[0] = {1, "AGO-1",  "Argo Bromo Anggrek", "Surabaya Pasar Turi", "Jakarta Gambir",   "06:00", "16:30", 630};
    daftarRute[1] = {2, "GBR-11", "Gajayana",           "Malang",               "Jakarta Gambir",   "15:00", "04:45", 825};
    daftarRute[2] = {3, "MNR-5",  "Manahan",            "Solo Balapan",         "Jakarta Gambir",   "08:00", "16:00", 480};
    daftarRute[3] = {4, "SDT-3",  "Sancaka Utama",      "Surabaya Gubeng",      "Yogyakarta",        "07:20", "12:00", 280};
    daftarRute[4] = {5, "LDJ-7",  "Lodaya",             "Bandung",              "Solo Balapan",     "09:00", "16:30", 450};

}

// === Insialisasi Kursi ===
void inisialisasiKursi(int idRute) {
    if (daftarKursi[idRute-1][0].idRute == idRute) return;
    
    double hargaEks, hargaBis, hargaEko;
        switch (idRute) {
        case 1: hargaEks=850000; hargaBis=550000; hargaEko=350000; break;
        case 2: hargaEks=900000; hargaBis=600000; hargaEko=380000; break;
        case 3: hargaEks=700000; hargaBis=450000; hargaEko=280000; break;
        case 4: hargaEks=500000; hargaBis=300000; hargaEko=180000; break;
        case 5: hargaEks=600000; hargaBis=380000; hargaEko=220000; break;
        default: hargaEks=700000; hargaBis=450000; hargaEko=280000;
    }
    
    for (int i = 0; i < MAX_KURSI; i++) {
    Kursi* k = &daftarKursi[idRute-1][i];
        
        k->nomor       = i + 1;
        k->idRute      = idRute;
        k->tersedia    = true;
        k->pemesanNama = "-";

        if (i < 10) {
            k->gerbong = "1";
            k->kelas   = "Eksekutif";
            k->harga   = hargaEks;
        } else if (i < 26) {
            k->gerbong = "2";
            k->kelas   = "Bisnis";
            k->harga   = hargaBis;
        } else {
            k->gerbong = "3";
            k->kelas   = "Ekonomi";
            k->harga   = hargaEko;
        }
    }
}

// === Tampilan ===
void header()  { 
    for(int i=0; i<68; i++) cout << "="; 
    cout << endl;
}

void hypen() { 
    for(int i=0; i<68; i++) cout << "-"; 
    cout << endl;
}

void headerProgram() {
    system("cls"); // Agar layar bersih setiap pindah menu (Windows)
    header();
    cout << "   *** SISTEM PEMESANAN TIKET KERETA API NUSANTARA EXPRESS ***\n";
    cout << "           Solusi Transportasi Cerdas & Terintegrasi\n";
    header();
}

string formatMenit(int totalMenit) {
    int jam = totalMenit / 60;
    int sisaMenit = totalMenit % 60;
    
    string hasil = to_string(jam) + "j " + (sisaMenit < 10 ? "0" : "") + to_string(sisaMenit) + "m";
    return hasil;
}

// === Rute Kereta ===
void tampilkanRute() {
    cout << "\n";
    cout << left
         << setw(4)  << "No"
         << setw(10) << "Kode"
         << setw(24) << "Nama Kereta"
         << setw(22) << "Rute"
         << setw(7)  << "Brgkt"
         << "Tiba\n";
    hypen();
    
    Rute* ptrRute = daftarRute; 
    for (int i = 0; i < MAX_RUTE; i++) {
        string ruteStr = (ptrRute + i)->asal + " -> " + (ptrRute + i)->tujuan;
        cout << left
             << setw(4)  << (i + 1)
             << setw(10) << (ptrRute + i)->kodeKereta
             << setw(24) << (ptrRute + i)->namaKereta
             << setw(22) << ruteStr
             << setw(7)  << (ptrRute + i)->jamBerangkat
             << (ptrRute + i)->jamTiba << "\n";
    }
    hypen();
}

bool pilihRute() {
    cout << "\n  [PILIH RUTE KERETA]\n";
    tampilkanRute();
    cout << "  Pilih nomor rute (1-" << MAX_RUTE << "): ";
    int pilih;
    
    // Validasi input agar tidak crash jika diinput huruf
    if (!(cin >> pilih)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "  >> Input harus angka!\n";
        return false;
    }

    if (pilih < 1 || pilih > MAX_RUTE) {
        cout << "  >> Nomor rute tidak valid.\n";
        return false;
    }

    ruteAktif = pilih - 1;
    Rute* r = &daftarRute[ruteAktif];

    //Inisialisasi hanya jika rute ini baru pertama kali dibuka
    inisialisasiKursi(r->id);

    cout << "  >> Rute dipilih: " << r->namaKereta
         << " (" << r->asal << " -> " << r->tujuan << ")\n";
    
    return true;
}

// === Sorting Section ===
void noKursi() {
    bool swapped;
    for (int i = 0; i < MAX_KURSI - 1; i++) {
        swapped = false;
        for (int j = 0; j < MAX_KURSI - i - 1; j++) {
            if (daftarKursi[ruteAktif][j].nomor > daftarKursi[ruteAktif][j+1].nomor) {
                swap(daftarKursi[ruteAktif][j], daftarKursi[ruteAktif][j+1]);
                swapped = true;
            }
        }
        if (!swapped) break; // Berhenti jika sudah urut
    }
}

void hargaKursi() {
    for (int i = 0; i < MAX_KURSI - 1; i++) {
        for (int j = 0; j < MAX_KURSI - i - 1; j++) {
            if (daftarKursi[ruteAktif][j].harga > daftarKursi[ruteAktif][j + 1].harga) {
                swap(daftarKursi[ruteAktif][j], daftarKursi[ruteAktif][j + 1]);
            }
        }
    }    
}

void kelasKursi() {
    auto nilaiKelas = [](const string& k) {
        if (k == "Eksekutif") return 1;
        if (k == "Bisnis")    return 2;
        return 3;
    };
    
    for (int i = 0; i < MAX_KURSI - 1; i++) {
        for (int j = 0; j < MAX_KURSI - i - 1; j++) {
            if (nilaiKelas(daftarKursi[ruteAktif][j].kelas) > nilaiKelas(daftarKursi[ruteAktif][j + 1].kelas)) {
                swap(daftarKursi[ruteAktif][j], daftarKursi[ruteAktif][j + 1]);
            }
        }
    }
}

// === Searching Section ===
int cariNoKursi(int nomor) {
    for (int i = 0; i < MAX_KURSI; i++) {
        if (daftarKursi[ruteAktif][i].nomor == nomor) {
            return i;
        }
    }
    return -1;
}

void cariKelasKursi(const string& kelas) {
    string kSearch = kelas;
    transform(kSearch.begin(), kSearch.end(), kSearch.begin(), ::tolower);
    
    cout << "\n  Kursi kosong kelas \"" << kelas << "\":\n";
    hypen();
    bool ada = false;
    
    for (int i = 0; i < MAX_KURSI; i++) {
        Kursi* k = &daftarKursi[ruteAktif][i]; 
        
        string kData = k->kelas;
        transform(kData.begin(), kData.end(), kData.begin(), ::tolower);
        
        if (kData == kSearch && k->tersedia) {
            cout << "  Kursi " << setw(3) << k->nomor
                 << " | Gerbong " << k->gerbong
                 << " | Rp " << fixed << setprecision(0) << k->harga << "\n";
            ada = true;
        }
    }
    if (!ada) cout << "  >> Tidak ada kursi kosong untuk kelas ini.\n";
    hypen();
}

void cariGerbongKursi(const string& gerbong) {
    cout << "\n  Kursi di Gerbong " << gerbong << ":\n";
    hypen();
    bool ada = false;
    
    for (int i = 0; i < MAX_KURSI; i++) {
        Kursi* k = &daftarKursi[ruteAktif][i];

        if (k->gerbong == gerbong) {
            cout << "  Kursi " << setw(3) << k->nomor
                 << " | " << setw(12) << k->kelas
                 << " | " << (k->tersedia ? "Kosong" : "Terisi [" + k->pemesanNama + "]")
                 << "\n";
            ada = true;
        }
    }
    if (!ada) cout << "  >> Gerbong tidak ditemukan.\n";
    hypen();
}

// === Denah Tempat Duduk ===
void denahKursi() {
    noKursi(); 
    
cout << "\n  DENAH KURSI [" << daftarRute[ruteAktif].namaKereta << "]\n";
    cout << "  [O]=Kosong  [X]=Terisi\n";
    hypen();

    Kursi* k = daftarKursi[ruteAktif];

    // --- GERBONG 1 ---
    cout << "  GERBONG 1 - EKSEKUTIF\n  ";
    for (int i = 0; i < 10; i++) {
        if (i == 5) cout << "  |  ";
        cout << (k[i].tersedia ? "[O]" : "[X]") << " ";
    }
    cout << "\n  ";
    for (int i = 0; i < 10; i++) {
        if (i == 5) cout << "  |  ";
        cout << setw(3) << k[i].nomor << " ";
    }
    cout << "\n\n";

    // --- GERBONG 2 ---
    cout << "  GERBONG 2 - BISNIS\n";
    for (int baris = 0; baris < 4; baris++) {
        cout << "  ";
        for (int kol = 0; kol < 4; kol++) {
            int idx = 10 + (baris * 4) + kol;
            if (idx >= 26) break;

            if (kol == 2) cout << "  |  ";
            cout << (k[idx].tersedia ? "[O]" : "[X]") << " ";
        }
        cout << "\n  ";
        for (int kol = 0; kol < 4; kol++) {
            int idx = 10 + (baris * 4) + kol;
            if (idx >= 26) break;

            if (kol == 2) cout << "  |  ";
            cout << setw(3) << k[idx].nomor << " ";
        }
        cout << "\n";
    }
    cout << "\n";

    // --- GERBONG 3 ---
    cout << "  GERBONG 3 - EKONOMI\n";
    for (int baris = 0; baris < 4; baris++) {  // 14 kursi → 4 baris terakhir ada 2
        cout << "  ";
        for (int kol = 0; kol < 4 && (26 + baris*4 + kol) < MAX_KURSI; kol++) {
            int idx = 26 + baris * 4 + kol;
            if (kol == 2) cout << "  |  ";
            cout << (k[idx].tersedia ? "[O]" : "[X]") << " ";
        }
        cout << "\n  ";
        for (int kol = 0; kol < 4 && (26 + baris*4 + kol) < MAX_KURSI; kol++) {
            int idx = 26 + baris * 4 + kol;
            if (kol == 2) cout << "  |  ";
            cout << setw(3) << k[idx].nomor << " ";
        }
        cout << "\n";
    }
    hypen();
}

// === Tampilan Tabel Kursi ===
void tabelKursi(bool kosong) {
    // Memanggil sort khusus untuk rute yang sedang aktif
    noKursi(); 

    cout << "\n  TABEL STATUS KURSI - " << daftarRute[ruteAktif].namaKereta << "\n";
    cout << left
         << setw(8)  << "No"
         << setw(10) << "Gerbong"
         << setw(14) << "Kelas"
         << setw(16) << "Harga (Rp)"
         << setw(12) << "Status"
         << "Pemesan\n";
    hypen();

    int tampil = 0;
    Kursi* k = daftarKursi[ruteAktif];

    for (int i = 0; i < MAX_KURSI; i++) {
        // Skip jika user hanya ingin melihat yang kosong, tapi kursi ini sudah terisi
        if (kosong && !k[i].tersedia) continue;

        cout << left
             << setw(8)  << k[i].nomor
             << "Gbg " << setw(6) << k[i].gerbong
             << setw(14) << k[i].kelas
             << "Rp " << setw(13) << fixed << setprecision(0) << k[i].harga
             << setw(12) << (k[i].tersedia ? "Kosong" : "TERISI")
             << k[i].pemesanNama << "\n";
        tampil++;
    }

    if (tampil == 0) {
        cout << "  >> Tidak ada kursi yang memenuhi kriteria.\n";
    }
    hypen();
}

// === Menu Cek Ketersediaan ===
void cekKetersediaan() {
    int sub;
    do {
        cout << "\n  [CEK KETERSEDIAAN KURSI]\n";
        cout << "  Kereta : " << daftarRute[ruteAktif].namaKereta
             << " | " << daftarRute[ruteAktif].asal
             << " -> " << daftarRute[ruteAktif].tujuan << "\n";
        hypen();
        cout << "  1. Denah visual kursi\n";
        cout << "  2. Lihat semua kursi (tabel)\n";
        cout << "  3. Lihat kursi KOSONG saja\n";
        cout << "  4. Cari kursi by nomor\n";
        cout << "  5. Cari kursi by kelas\n";
        cout << "  6. Cari kursi by gerbong\n";
        cout << "  7. Tampilkan diurutkan by harga\n";
        cout << "  8. Tampilkan diurutkan by kelas\n";
        cout << "  0. Kembali\n";
        cout << "  Pilihan: ";
        cin >> sub;
        cin.ignore(); // Membersihkan buffer agar getline di case bawah tidak terlewati

        // Pointer bantuan agar kode lebih pendek
        Kursi* k = daftarKursi[ruteAktif];

        switch (sub) {
            case 1: denahKursi(); break;
            case 2: tabelKursi(false); break;
            case 3:
                cout << "\n  [KURSI KOSONG]\n";
                tabelKursi(true);
                break;
            case 4: {
                int nomor;
                cout << "  Nomor kursi (1-" << MAX_KURSI << "): ";
                cin >> nomor;
                int idx = cariNoKursi(nomor);
                
                if (idx == -1) {
                    cout << "  >> Kursi tidak ditemukan.\n";
                } else {
                    cout << "\n  Detail Kursi " << nomor << ":\n";
                    cout << "  Gerbong : " << k[idx].gerbong << "\n";
                    cout << "  Kelas   : " << k[idx].kelas << "\n";
                    cout << "  Harga   : Rp " << fixed << setprecision(0) << k[idx].harga << "\n";
                    cout << "  Status  : " << (k[idx].tersedia ? "Kosong" : "Terisi") << "\n";
                    if (!k[idx].tersedia) {
                        cout << "  Pemesan : " << k[idx].pemesanNama;
                    };
                }
                break;
            }
            case 5: {
                string kelas;
                cout << "  Kelas (Eksekutif / Bisnis / Ekonomi): ";
                getline(cin, kelas);
                cariKelasKursi(kelas);
                break;
            }
            case 6: {
            string gbg;
            cout << "  Nomor gerbong (1/2/3): ";
            cin >> gbg;
            cin.ignore(1000, '\n');
            cariGerbongKursi(gbg);
            break;
            }
            case 7:
                hargaKursi();
                cout << "\n  [KURSI DIURUTKAN BY HARGA]\n";
                tabelKursi(false);
                noKursi();
                break;
            case 8:
                kelasKursi();
                cout << "\n  [KURSI DIURUTKAN BY KELAS]\n";
                tabelKursi(false);
                noKursi();
                break;
            case 0: break;
            default: cout << "  >> Pilihan tidak valid.\n";
        }
    } while (sub != 0);
}

// === Menu Pesan Kursi ===
void menuPesanKursi() {
    cout << "\n  [PEMESANAN TIKET KERETA]\n";
    Rute& r = daftarRute[ruteAktif];
    cout << "  Kereta    : " << r.namaKereta << " (" << r.kodeKereta << ")\n";
    cout << "  Rute      : " << r.asal << " -> " << r.tujuan << "\n";
    cout << "  Berangkat : " << r.jamBerangkat << "  |  Tiba: " << r.jamTiba << "\n";
    hypen();

    // 1. Tampilkan denah rute aktif
    denahKursi(); 

    // Data pemesan
    cin.ignore();
    string nama;
    cout << "  Nama lengkap    : "; getline(cin, nama);

    int jumlah;
    cout << "  Jumlah tiket (maks 10): "; cin >> jumlah;
    if (jumlah < 1 || jumlah > 10) {
        cout << "  >> Jumlah tidak valid.\n";
        return;
    }

    int    kursiDipilih[10];
    double hargaKursi[10];
    double totalHarga = 0;
    int    berhasil   = 0;

    Kursi* k = daftarKursi[ruteAktif];

    for (int i = 0; i < jumlah; i++) {
        int nomor;
        cout << "  Nomor kursi ke-" << (i+1) << ": ";
        cin >> nomor;

        int idx = cariNoKursi(nomor);
        if (idx == -1) {
            cout << "  >> Kursi " << nomor << " tidak ditemukan.\n";
            continue;
        }
        if (!k[idx].tersedia) {
            cout << "  >> Kursi " << nomor << " sudah terisi.\n";
            continue;
        }

        k[idx].tersedia    = false;
        k[idx].pemesanNama = nama;

        kursiDipilih[berhasil] = nomor;
        hargaKursi[berhasil]   = k[idx].harga;
        totalHarga += k[idx].harga;
        berhasil++;

        cout << "  >> Kursi " << nomor << " (" << k[idx].kelas << ") ditambahkan.\n";
    }

    if (berhasil == 0) {
        cout << "  >> Transaksi dibatalkan karena tidak ada kursi dipilih.\n";
        return;
    }

    // Hitung pembayaran
    double bayar = 0;
    cout << "\n  Total Bayar : Rp " << fixed << setprecision(0) << totalHarga << "\n";
    cout << "  Jumlah Uang : Rp "; cin >> bayar;
    while (bayar < totalHarga) {
        cout << "  >> Uang kurang! Masukkan lagi: Rp ";
        cin >> bayar;
    }
    double kembalian = bayar - totalHarga;

    // 2. Penyimpanan Transaksi 
    Transaksi& t    = daftarTransaksi[jumlahTransaksi];
    t.idTransaksi   = idTransaksiBerikutnya++;
    t.idRute        = ruteAktif;
    t.namaPemesan   = nama;
    t.jumlahKursi   = berhasil;
    t.totalHarga    = totalHarga;
    t.bayar         = bayar;
    t.kembalian     = kembalian;
    for (int i = 0; i < berhasil; i++) {
        t.nomorKursi[i]  = kursiDipilih[i];
    }
    jumlahTransaksi++;

    // 3. CETAK STRUK (Simplified for brevity)
    system("cls"); // Membersihkan layar agar fokus ke struk
    cout << "\n==============================================\n";
    cout << "           STRUK PEMBAYARAN TIKET             \n";
    cout << "           NUSANTARA EXPRESS TRAIN            \n";
    cout << "==============================================\n";
    
    cout << left << setw(15) << " ID Transaksi" << ": TKT-" << t.idTransaksi << "\n";
    cout << left << setw(15) << " Kereta"       << ": " << r.namaKereta << "\n";
    cout << left << setw(15) << " Penumpang"    << ": " << nama << "\n";
    
    cout << left << setw(15) << " Kursi"        << ": ";
    for(int i=0; i < berhasil; i++) {
        cout << kursiDipilih[i] << (i < berhasil - 1 ? ", " : "");
    }
    
    cout << "\n----------------------------------------------\n";
    // fixed << setprecision(0) gunanya agar harga tidak jadi 1.5e+06 (format saintifik)
    cout << left << setw(15) << " TOTAL HARGA"  << ": Rp " << fixed << setprecision(0) << totalHarga << "\n";
    cout << left << setw(15) << " BAYAR"        << ": Rp " << fixed << setprecision(0) << bayar << "\n";
    cout << left << setw(15) << " KEMBALI"      << ": Rp " << fixed << setprecision(0) << kembalian << "\n";
    cout << "==============================================\n";
    cout << "  Terima Kasih, Selamat Menikmati Perjalanan! \n";
    cout << "==============================================\n";
    
    system("pause");
}

// === Akumulasi Transaksi ===
void menuAkumulasi() {
    int sub;
    do {
        cout << "\n  [AKUMULASI & RIWAYAT TRANSAKSI]\n";
        cout << "  1. Lihat semua riwayat transaksi\n";
        cout << "  2. Cari transaksi by ID\n";
        cout << "  3. Rekap & total pendapatan\n";
        cout << "  0. Kembali\n";
        cout << "  Pilihan: ";
        cin >> sub;

        switch (sub) {
            case 1: {
                if (jumlahTransaksi == 0) {
                    cout << "  >> Belum ada transaksi.\n";
                    break;
                }
                hypen();
                for (int i = 0; i < jumlahTransaksi; i++) {
                    Transaksi& t = daftarTransaksi[i];
                    string namaKereta = daftarRute[t.idRute].namaKereta;

                    cout << "  TKT-" << t.idTransaksi
                         << " | " << left << setw(15) << namaKereta
                         << " | " << setw(15) << t.namaPemesan
                         << " | " << t.jumlahKursi << " tiket"
                         << " | Rp " << fixed << setprecision(0) << t.totalHarga << "\n";
                }
                hypen();
                break;
            }
            case 2: {
                int idCari;
                cout << "  Masukkan ID transaksi (contoh: 2001): ";
                cin >> idCari;
                bool ditemukan = false;
                for (int i = 0; i < jumlahTransaksi; i++) {
                    if (daftarTransaksi[i].idTransaksi == idCari) {
                        Transaksi& t = daftarTransaksi[i];
                        string namaKereta = daftarRute[t.idRute].namaKereta;
                        
                        hypen();
                        cout << "  ID Transaksi : TKT-" << t.idTransaksi << "\n";
                        cout << "  Kereta       : " << namaKereta << "\n";
                        cout << "  Pemesan      : " << t.namaPemesan << "\n";
                        cout << "  Kursi        : ";
                        for (int j = 0; j < t.jumlahKursi; j++)
                            cout << t.nomorKursi[j] << (j < t.jumlahKursi-1 ? ", " : "");
                        cout << "\n  Total Harga  : Rp " << fixed << setprecision(0) << t.totalHarga << "\n";
                        hypen();
                        ditemukan = true;
                        break;
                    }
                }
                if (!ditemukan) cout << "  >> Transaksi tidak ditemukan.\n";
                break;
            }
            case 3: {
                double grandTotal = 0;
                int totalTiket = 0;
                int kosong = 0;

                for (int i = 0; i < jumlahTransaksi; i++) {
                    grandTotal += daftarTransaksi[i].totalHarga;
                    totalTiket += daftarTransaksi[i].jumlahKursi;
                }

                for (int i = 0; i < MAX_KURSI; i++) {
                    if (daftarKursi[ruteAktif][i].tersedia) {
                        kosong++;
                    }
                }

                cout << "\n  ================ REKAP PENDAPATAN ================\n";
                cout << "  Kereta Saat Ini   : " << daftarRute[ruteAktif].namaKereta << "\n";
                cout << "  Total Transaksi   : " << jumlahTransaksi << " transaksi\n";
                cout << "  Tiket Terjual     : " << totalTiket << " kursi\n";
                cout << "  Kursi Kosong (Kini): " << kosong << " kursi\n";
                
                // Rumus okupansi
                double okupansi = (double)(MAX_KURSI - kosong) / MAX_KURSI * 100;
                cout << "  Tingkat Okupansi  : " << fixed << setprecision(1) << okupansi << "%\n";
                cout << "  TOTAL PENDAPATAN  : Rp " << fixed << setprecision(0) << grandTotal << "\n";
                cout << "  ==================================================\n";
                break;
            }
            case 0: break;
            default: cout << "  >> Pilihan tidak valid.\n";
        }
    } while (sub != 0);
}

int main() {
    inisialisasiRute();
    int pilihan;
    
    // Harus pilih rute dulu sekali di awal
    headerProgram();
    while(!pilihRute()); 

    do {
        headerProgram();
        cout << "  1. Pilih/Ganti Rute\n";
        cout << "  2. Cek Kursi & Cari\n";
        cout << "  3. Pesan Tiket\n";
        cout << "  4. Riwayat & Pendapatan\n";
        cout << "  0. Keluar\n";
        cout << "  Pilihan: "; cin >> pilihan;

        switch(pilihan) {
            case 1: pilihRute(); break;
            case 2: cekKetersediaan(); break;
            case 3: menuPesanKursi(); break;
            case 4: menuAkumulasi(); break;
        }
    } while (pilihan != 0);

    return 0;
}