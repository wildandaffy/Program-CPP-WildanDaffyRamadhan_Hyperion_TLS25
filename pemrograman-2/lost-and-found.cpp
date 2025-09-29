#include <iostream>
#include <cstring>
#include <cctype>
#include <cstdio>
#include <cstdlib>
using namespace std;

const int MAX_LEN = 100;
bool isVokal(char c) {
    char upper_c = toupper(c); 
    return (upper_c == 'A' || upper_c == 'E' || upper_c == 'I' || upper_c == 'O' || upper_c == 'U');
}

void balikkanUrutan(char arr[], int len) {
    int kiri = 0;
    int kanan = len - 1;

    while (kiri < kanan) {
        char temp = arr[kiri]; 
        arr[kiri] = arr[kanan]; 
        arr[kanan] = temp; 

        kiri++; 
        kanan--; 
    }
}

// FUNGSI ENKRIPSI

void enkripsiJakarta(char kataAsli[], char sandiAkhir[]) {
    int len = strlen(kataAsli);
    if (len == 0) return;

    // Filter Konsonan dan Ambil Huruf Pertama
    char konsonan[MAX_LEN];
    int k_idx = 0;
    char hurufPertama = kataAsli[0]; 

    for (int i = 0; i < len; ++i) {
        if (isalpha(kataAsli[i]) && !isVokal(kataAsli[i])) {
            konsonan[k_idx++] = kataAsli[i]; 
        }
    }
    konsonan[k_idx] = '\0';
    int k_len = k_idx;

    if (k_len == 0) {
        sandiAkhir[0] = '\0';
        return;
    }

    // Balik Urutan Konsonan
    balikkanUrutan(konsonan, k_len);

    // Sisipkan Kode ASCII Huruf Pertama di Tengah
    int ascii_kode = (int)hurufPertama;
    char ascii_str[5]; 
    snprintf(ascii_str, sizeof(ascii_str), "%d", ascii_kode);

    int titik_tengah = k_len / 2;

    // Gabungkan 3 bagian
    strncpy(sandiAkhir, konsonan, titik_tengah);
    sandiAkhir[titik_tengah] = '\0';
    strcat(sandiAkhir, ascii_str);
    strcat(sandiAkhir, konsonan + titik_tengah);
}

// FUNGSI DEKRIPSI

void dekripsiJakarta(char sandiAkhir[], char konsonanAsli[], char& hurufPertama) {
    int len = strlen(sandiAkhir);
    if (len < 3) {
        hurufPertama = '\0'; 
        return;
    }

    char sandi_temp[MAX_LEN * 2];
    strcpy(sandi_temp, sandiAkhir);
    
    char ascii_str[5] = "";
    char konsonan_gabungan[MAX_LEN] = "";

    // Ekstraksi Kode ASCII (Angka di Tengah)
    int start_ascii = -1;
    int end_ascii = -1;

    for (int i = 0; i < len; ++i) {
        if (isdigit(sandi_temp[i])) {
            if (start_ascii == -1) start_ascii = i;
            end_ascii = i;
        } else if (start_ascii != -1 && end_ascii != -1 && isalpha(sandi_temp[i])) {
            break;
        }
    }

    if (start_ascii == -1) {
        hurufPertama = '\0';
        return;
    }

    // Ekstrak string ASCII
    strncpy(ascii_str, sandi_temp + start_ascii, end_ascii - start_ascii + 1);
    ascii_str[end_ascii - start_ascii + 1] = '\0';

    // Gabungkan Konsonan (Bagian Kiri + Bagian Kanan)
    strncpy(konsonan_gabungan, sandi_temp, start_ascii);
    konsonan_gabungan[start_ascii] = '\0';
    strcat(konsonan_gabungan, sandi_temp + end_ascii + 1);
    
    int k_len = strlen(konsonan_gabungan);

    // Balik Konsonan untuk Mendapatkan Urutan Asli
    balikkanUrutan(konsonan_gabungan, k_len);
    strcpy(konsonanAsli, konsonan_gabungan); 

    // Konversi Kode ASCII kembali menjadi Huruf Pertama
    int ascii_val = atoi(ascii_str); 
    hurufPertama = (char)ascii_val;
}

// FUNGSI UTAMA

int main() {
    char dataInput[MAX_LEN];
    char sandiOutput[MAX_LEN * 2];
    int pilihan;

    cout << "MESIN SANDI" << endl;
    cout << "CATATAN: Dekripsi HANYA mengembalikan kerangka kata (konsonan dan huruf pertama)!" << endl;
    cout << "Pilih Mode Operasi:" << endl;
    cout << "1. Enkripsi (Membuat Sandi)" << endl;
    cout << "2. Dekripsi (Mengurai Sandi Parsial)" << endl;
    cout << "Pilihan Anda (1 atau 2): ";
    
    if (!(cin >> pilihan)) {
        cout << "\nInput harus angka. Program dihentikan." << endl;
        return 1;
    }

    cin.ignore(1000, '\n'); 

    if (pilihan == 1) {
        cout << "\nMODE: ENKRIPSI" << endl;
        cout << "Masukkan Kata Asli (mis. Jakarta): ";
        cin.getline(dataInput, MAX_LEN); 
        
        enkripsiJakarta(dataInput, sandiOutput);
        
        cout << "\n[HASIL ENKRIPSI]" << endl;
        cout << "KATA SANDI AKHIR: " << sandiOutput << endl;
        
    } else if (pilihan == 2) {
        char konsonanAsli[MAX_LEN];
        char hurufPertama;

        cout << "\nMODE: DEKRIPSI PARSIAL" << endl;
        cout << "Masukkan Kata Sandi (mis. GNR84GNT): ";
        cin.getline(dataInput, MAX_LEN * 2); 
        
        dekripsiJakarta(dataInput, konsonanAsli, hurufPertama);

        cout << "\n[HASIL DEKRIPSI]" << endl;
        cout << "Huruf Pertama Kata Asli: " << hurufPertama << endl;
        cout << "Urutan Konsonan Asli: " << konsonanAsli << endl;
        
    } else {
        cout << "\nPilihan tidak valid. Program dihentikan." << endl;
        return 1;
    }

    cout << "===============================================" << endl;
    return 0;
}