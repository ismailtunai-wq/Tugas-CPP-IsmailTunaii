#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <cstdlib>

using namespace std;

// Struktur data standar mahasiswa
struct Mahasiswa {
    string nim;
    string nama;
    float tugas;
    float uts;
    float uas;
};

// Fungsi menghitung Nilai Akhir (20% Tugas, 30% UTS, 50% UAS)
float hitungNilaiAkhir(float t, float ut, float ua) {
    return (0.20f * t) + (0.30f * ut) + (0.50f * ua);
}

// Fungsi menghitung Rata-rata Murni 3 komponen nilai
float hitungRataRataMurni(float t, float ut, float ua) {
    return (t + ut + ua) / 3.0f;
}

// 1. Tambah Data Mahasiswa
void tambahData(vector<Mahasiswa>& daftar) {
    Mahasiswa mhs;
    cout << "\n--- TAMBAH DATA MAHASISWA ---\n";
    cout << "Masukkan NIM  : "; cin >> mhs.nim;
    
    // Validasi NIM unik
    for (size_t i = 0; i < daftar.size(); i++) {
        if (daftar[i].nim == mhs.nim) {
            cout << "Error: NIM sudah terdaftar!\n";
            return;
        }
    }
    
    cin.ignore();
    cout << "Masukkan Nama : "; getline(cin, mhs.nama);
    
    // Validasi nilai rentang 0-100
    do {
        cout << "Nilai Tugas (0-100): "; cin >> mhs.tugas;
    } while (mhs.tugas < 0 || mhs.tugas > 100);
    
    do {
        cout << "Nilai UTS (0-100)  : "; cin >> mhs.uts;
    } while (mhs.uts < 0 || mhs.uts > 100);
    
    do {
        cout << "Nilai UAS (0-100)  : "; cin >> mhs.uas;
    } while (mhs.uas < 0 || mhs.uas > 100);
    
    daftar.push_back(mhs);
    cout << "Data berhasil ditambahkan ke memori!\n";
}

// 2. Tampilkan Semua Data
void tampilkanSemua(const vector<Mahasiswa>& daftar) {
    if (daftar.empty()) {
        cout << "\nDatabase kosong! Tidak ada data.\n";
        return;
    }
    
    cout << "\n" << string(85, '=') << "\n";
    cout << left << setw(15) << "NIM" 
         << setw(20) << "NAMA" 
         << setw(10) << "TUGAS" 
         << setw(10) << "UTS" 
         << setw(10) << "UAS" 
         << setw(10) << "RATA2" 
         << setw(10) << "N. AKHIR" << endl;
    cout << string(85, '=') << "\n";
    
    for (size_t i = 0; i < daftar.size(); i++) {
        float r2 = hitungRataRataMurni(daftar[i].tugas, daftar[i].uts, daftar[i].uas);
        float na = hitungNilaiAkhir(daftar[i].tugas, daftar[i].uts, daftar[i].uas);
        
        cout << left << setw(15) << daftar[i].nim 
             << setw(20) << daftar[i].nama 
             << setw(10) << fixed << setprecision(2) << daftar[i].tugas 
             << setw(10) << daftar[i].uts 
             << setw(10) << daftar[i].uas 
             << setw(10) << r2 
             << setw(10) << na << endl;
    }
    cout << string(85, '=') << "\n";
}

// 3. Cari Data Berdasarkan NIM
void cariData(const vector<Mahasiswa>& daftar) {
    string cariNim;
    cout << "\nMasukkan NIM yang dicari: "; cin >> cariNim;
    
    for (size_t i = 0; i < daftar.size(); i++) {
        if (daftar[i].nim == cariNim) {
            cout << "\nData Ditemukan:\n";
            cout << "NIM        : " << daftar[i].nim << endl;
            cout << "Nama       : " << daftar[i].nama << endl;
            cout << "Nilai Tugas: " << daftar[i].tugas << endl;
            cout << "Nilai UTS  : " << daftar[i].uts << endl;
            cout << "Nilai UAS  : " << daftar[i].uas << endl;
            cout << "Rata-rata  : " << fixed << setprecision(2) << hitungRataRataMurni(daftar[i].tugas, daftar[i].uts, daftar[i].uas) << endl;
            cout << "Nilai Akhir: " << fixed << setprecision(2) << hitungNilaiAkhir(daftar[i].tugas, daftar[i].uts, daftar[i].uas) << endl;
            return;
        }
    }
    cout << "Tidak ditemukan.\n";
}

// 4. Hapus Data Berdasarkan NIM
void hapusData(vector<Mahasiswa>& daftar) {
    string hapusNim;
    cout << "\nMasukkan NIM yang ingin dihapus: "; cin >> hapusNim;
    
    for (size_t i = 0; i < daftar.size(); i++) {
        if (daftar[i].nim == hapusNim) {
            daftar.erase(daftar.begin() + i);
            cout << "Data dengan NIM " << hapusNim << " berhasil dihapus dari memori.\n";
            return;
        }
    }
    cout << "Error: NIM tidak ditemukan.\n";
}

// 5. Hitung Rata-rata Nilai Akhir Seluruh Mahasiswa
void hitungRataRataKelas(const vector<Mahasiswa>& daftar) {
    if (daftar.empty()) {
        cout << "\nBelum ada data untuk dihitung.\n";
        return;
    }
    
    float total = 0;
    for (size_t i = 0; i < daftar.size(); i++) {
        total += hitungNilaiAkhir(daftar[i].tugas, daftar[i].uts, daftar[i].uas);
    }
    
    float rataKelas = total / daftar.size();
    cout << "\nJumlah Mahasiswa: " << daftar.size() << " orang\n";
    cout << "Rata-rata Nilai Akhir Seluruh Mahasiswa: " << fixed << setprecision(2) << rataKelas << endl;
}

// 6. Simpan Data ke File
void simpanKeFile(const vector<Mahasiswa>& daftar, const string& namaFile) {
    ofstream fileOut(namaFile.c_str());
    if (!fileOut) {
        cout << "Gagal membuka file penyimpanan.\n";
        return;
    }
    
    for (size_t i = 0; i < daftar.size(); i++) {
        fileOut << daftar[i].nim << "|" 
                << daftar[i].nama << "|" 
                << daftar[i].tugas << "|" 
                << daftar[i].uts << "|" 
                << daftar[i].uas << "\n";
    }
    fileOut.close();
    cout << "Data berhasil disimpan ke file '" << namaFile << "'.\n";
}

// 7. Muat Data dari File (Otomatis & Manual)
void muatDariFile(vector<Mahasiswa>& daftar, const string& namaFile) {
    ifstream fileIn(namaFile.c_str());
    
    // Jika file belum ada, otomatis buat database awal berisi data Ismail Tunai
    if (!fileIn) {
        Mahasiswa mhsAwal = {"F401125013", "Ismail Tunai", 90.0f, 93.0f, 93.0f};
        daftar.push_back(mhsAwal);
        
        ofstream fileBaru(namaFile.c_str());
        fileBaru << "F401125013|Ismail Tunai|90.0|93.0|93.0\n";
        fileBaru.close();
        return;
    }
    
    daftar.clear();
    string baris;
    while (getline(fileIn, baris)) {
        if (baris.empty()) continue;
        stringstream ss(baris);
        Mahasiswa mhs;
        string tgsStr, utsStr, uasStr;
        
        getline(ss, mhs.nim, '|');
        getline(ss, mhs.nama, '|');
        getline(ss, tgsStr, '|');
        getline(ss, utsStr, '|');
        getline(ss, uasStr, '|');
        
        stringstream(tgsStr) >> mhs.tugas;
        stringstream(utsStr) >> mhs.uts;
        stringstream(uasStr) >> mhs.uas;
        
        daftar.push_back(mhs);
    }
    fileIn.close();
    cout << "[SISTEM] Berhasil memuat " << daftar.size() << " data mahasiswa.\n";
}

// Fungsi Utama Program
int main() {
    vector<Mahasiswa> database;
    const string FILE_DATA = "data_mahasiswa.txt";
    
    // Fitur 7: Muat data otomatis di awal program
    muatDariFile(database, FILE_DATA);
    system("pause");
    
    int pilihan = 0;
    while (pilihan != 8) {
        system("cls");
        cout << "====================================\n";
        cout << "      SISTEM INFORMASI AKADEMIK     \n";
        cout << "====================================\n";
        cout << "1. Tambah Data Mahasiswa\n";
        cout << "2. Tampilkan Semua Data\n";
        cout << "3. Cari Data Berdasarkan NIM\n";
        cout << "4. Hapus Data Berdasarkan NIM\n";
        cout << "5. Hitung Rata-rata Nilai Akhir\n";
        cout << "6. Simpan Data ke File\n";
        cout << "7. Muat Ulang Data dari File\n";
        cout << "8. Keluar\n";
        cout << "====================================\n";
        cout << "Pilih Menu (1-8): ";
        cin >> pilihan;
        
        switch (pilihan) {
            case 1: tambahData(database); break;
            case 2: tampilkanSemua(database); break;
            case 3: cariData(database); break;
            case 4: hapusData(database); break;
            case 5: hitungRataRataKelas(database); break;
            case 6: simpanKeFile(database, FILE_DATA); break;
            case 7: muatDariFile(database, FILE_DATA); cout << "Data berhasil dimuat ulang!\n"; break;
            case 8: cout << "\nProgram selesai. Terima kasih!\n"; break;
            default: cout << "Pilihan tidak valid!\n"; break;
        }
        
        if (pilihan != 8) {
            cout << "\n";
            system("pause");
        }
    }
    return 0;
}
